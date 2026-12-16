
#include "main.h"
#include "FreeRTOS.h"
#include "portmacro.h"
#include "projdefs.h"
#include "semphr.h"
#include "stm32f103xe.h"
#include "stm32f1xx_hal_spi.h"
#include "task.h"
#include "image_a.h"
#include "image_b.h"

/**
 * @note  关于函数 static 与否的判断原则:
 *        决定一个函数是否应该是 static 的，唯一标准是——
 *        "这个函数有没有被本文件（.c）之外的代码，通过函数名直接调用？"
 *        而不是"这个函数属于初始化/循环扫描/任务协调等哪一类功能"。
 *
 *        在当前驱动层(Driver) - 实例层(InstanceN) - 任务层(XxxTask)
 *        这套三层架构中，跨文件调用通常发生在：
 *          1. 驱动层 ←→ 实例层（如 Buzzer_Init 被 Buzzer1_Init 调用）
 *          2. 实例层 ←→ 任务层（如 Buzzer1_Init/Scan 被 vBuzzer_Task 调用）
 *          3. 实例层 ←→ 另一实例树的实例层（横向协作，如 Key1Callback
 *             调用 Buzzer1_Trigger，两个本不相关的模块直接互相协作）
 *        以上几类关系中，被调用的那一方需要去掉 static；
 *        但即使某个函数在语义/功能上"跟任务协调有关"（如 Key1Callback内部触发了蜂鸣器），
 *        只要它本身从未被外部文件点名调用、只在本
 *        文件内以函数指针形式被间接执行（如通过 KeyCallback 字段），
 *        它依然应该保持 static——调用的方向，而不是功能类别，才是判断依据。
 */

static SemaphoreHandle_t xSmphrForDMA;

static void BackLightControl(uint8_t on);
static void Reset(void);
static void SendCmd(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);
static void SetRowRange(uint16_t Start, uint16_t End);
static void SetColRange(uint16_t Start, uint16_t End);
static void ShowImage(const uint16_t pImage[], uint16_t Size);
static void ShowImage1(void);
static void ShowImage2(void);


/**
 * @brief  LCD初始化，先点亮背光，之后复位等待唤醒
 * @param  None
 * @retval None
*/
void LCDTask_Init(void)
{
    xSmphrForDMA = xSemaphoreCreateBinary();
    // 对于LCD屏幕实例的初始化
    BackLightControl(1);
    Reset();

}

/**
 * @brief  ST7789VI型号LCD屏幕任务函数
 * @param  pvParameters 空指针以供外部传入参数
 * @retval None
*/
void vLCDTask(void *pvParameters)
{
    //LCDTask_Init();

    // 创建一个数组，可装下10个字节（uint8为一个字节）
    uint8_t dataToSend[10];
    // 发送指令退出睡眠
    SendCmd(0x11);
    // 硬件要求延迟125 ms
    HAL_Delay(125);
    // 设置数据帧格式RGB=565
    SendCmd(0x3a);
    
    dataToSend[0] = 0x55;
    SendData(dataToSend, 1);
    // 开启屏幕显示
    SendCmd(0x29);


    for (; ; ) 
    {
        ShowImage1();
        vTaskDelay(pdMS_TO_TICKS(300));
        ShowImage2();
        vTaskDelay(pdMS_TO_TICKS(300));
    }
    vTaskDelete(NULL);
}

/**
 * @brief  控制ST7789VI型号LCD屏幕背光
 * @param  uint8_t on 外部作用，启动背光的trigger 1为亮光；0为灭
 * @retval None
*/
static void BackLightControl(uint8_t on)
{
    HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
 * @brief  对ST7789VI型号LCD屏幕进行复位处理（根据手册中规定的操作流程）
 * @param  None
 * @retval None
*/
static void Reset(void)
{
    // 1.放置低电平持续1ms
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
    // 2.放置高电平持续5ms
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(5);
}

/**
 * @brief  ST7789VI型号LCD屏幕的命令模式
 * @param  Cmd - 要发送的命令字节
 * @retval None
*/
static void SendCmd(uint8_t Cmd)
{
    extern SPI_HandleTypeDef hspi1;
    // RS = 0 为命令模式
    HAL_GPIO_WritePin(LCD_Receive_Send_GPIO_Port, LCD_Receive_Send_Pin, GPIO_PIN_RESET);
    // NSS = 0 为使能片选（选中LCD屏幕为从机，slave select）
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    // SPI 发送信号 {0x03}
    HAL_SPI_Transmit(&hspi1, &Cmd, 1, HAL_MAX_DELAY);
    // NSS = 1 取消片选（发送结束）
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);

}

/**
 * @brief  ST7789VI型号LCD屏幕的数据模式
 * @param  pData - 要发送的数据，以数组的地址传入，数据实时更新
 * @param  Size - 数组长度
 * @retval None
*/
static void SendData(uint8_t *pData, uint16_t Size)
{
    extern SPI_HandleTypeDef hspi1;
    // RS = 1 为数据模式
    HAL_GPIO_WritePin(LCD_Receive_Send_GPIO_Port, LCD_Receive_Send_Pin, GPIO_PIN_SET);
    // NSS = 0 为使能片选（选中LCD屏幕为从机，slave select）
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    // // SPI 发送信号 Data (使用轮询标志位，如果图片过大或SPI波特率很低，则会阻塞其他任务，旧设计)
    // HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);

    // 新设计：通过DMA发送数据
    HAL_SPI_Transmit_DMA(&hspi1, pData, Size);

    
    // 取信号，等待数据发送完成
    xSemaphoreTake(xSmphrForDMA, portMAX_DELAY);


    // NSS = 1 取消片选（发送结束）
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);

}


void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        BaseType_t xHigherPirorityTaskWoken = pdFALSE;

        xSemaphoreGiveFromISR(xSmphrForDMA, &xHigherPirorityTaskWoken);

        portYIELD_FROM_ISR(xHigherPirorityTaskWoken);
    
    }
}





/**
 * @brief 在成功实现一个实验，比如显示图像之后，可以就地将初始化中涉及到具体配置的部分（指令+参数）封装为具体的函数以供使用
 */

/**
 * @brief  显示行的范围，在LCD屏幕中设置行边界显示图像，自左至右哪里开始哪里结束
 * @param  Start - 开始显示图像的行
 * @param  End - 结束显示的行
 * @retval None
*/
static void SetRowRange(uint16_t Start, uint16_t End)
{
    //设置行范围
    SendCmd(0x2b);

    // 掩码取低位，>>取高位
    // uint8_t S_L, S_H, E_L, E_H;
    // uint8_t RangeData[4];
    // S_H = Start >> 8;
    // S_L = Start & 0xFF;
    // E_H = End   >> 8;
    // E_L = End   & 0xFF;

    // RangeData[0] = (uint8_t) S_H;
    // RangeData[1] = (uint8_t) S_L;
    // RangeData[2] = (uint8_t) E_H;
    // RangeData[3] = (uint8_t) E_L;

    // SendData(RangeData, 4);

    /*简化代码如下*/
    uint8_t RowRangeData[4] = {
        (uint8_t)(Start >> 8), (uint8_t)(Start & 0xFF),
        (uint8_t)(End   >> 8), (uint8_t)(End   & 0xFF)
    };

    SendCmd(0x2b);
    SendData(RowRangeData, 4);

}

/**
 * @brief  显示列的范围，在LCD屏幕中设置列边界显示图像，自上至下哪里开始哪里结束（传输线在最底端）
 * @param  Start - 开始显示图像的列
 * @param  End - 结束显示的列
 * @retval None
*/
static void SetColRange(uint16_t Start, uint16_t End)
{
    uint8_t ColRangeData[4] = {
        (uint8_t)(Start >> 8), (uint8_t)(Start & 0xFF),
        (uint8_t)(End   >> 8), (uint8_t)(End   & 0xFF)
    };

    SendCmd(0x2a);
    SendData(ColRangeData, 4);
}
    /**
     * 在屏幕显示当中，填充图片的指令为0x2c，参数按照之前设置的RGB565格式（5+6+5=16位）。
     * 但是需要注意，stm32是小端储存，ST7789VI是大端储存，需要将高八位和第八位倒置。
     * 例如红色为 0b 1111 1000 0000 0000 = 0xF800,但是在写入的时候要倒置为00f8。
     */

/**
 * @brief  显示图像，图像自左向右，自上而下填充色彩数据.
 *         在屏幕显示当中，填充图片的指令为0x2c，参数按照之前设置的RGB565格式（5+6+5=16位）。
 *         但是需要注意，stm32是小端储存，ST7789VI是大端储存，需要将高八位和第八位倒置。
 *         例如红色为 0b 1111 1000 0000 0000 = 0xF800,但是在写入的时候要倒置为00f8。
 * @param  pImage[] - 要显示的图像数据，按照RGB565为16位并且高八位第八位对调适应stm32小端储存
 * @param  Size - 图像数据长度(像素点数量)
 * @retval None
*/
static void ShowImage(const uint16_t pImage[], uint16_t Size)
{
    SendCmd(0x2c);

    // 发送数据要求uint8_t类型，但是传入的数组长度要求16位，所以*2
    SendData((uint8_t *)pImage, Size * 2);
}

static void ShowImage1(void)
{
    SetRowRange(80, 239);
    SetColRange(60, 179);
    ShowImage(image_a, 160*120);

}
static void ShowImage2(void)
{

    SetRowRange(80, 239);
    SetColRange(60, 179);
    ShowImage(image_b, 160*120);
}



