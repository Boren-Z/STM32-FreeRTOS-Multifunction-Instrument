
#include "main.h"
#include "stm32f103xe.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_def.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_spi.h"
#include <stdint.h>
#include <string.h>


static void BackLightControl(uint8_t on);

static void Reset(void);

static void SendCmd(uint8_t Cmd);

static void SendData(uint8_t *pData, uint16_t Size);

// static void SetRowRange(uint16_t Start, uint16_t End);

// static void SetColumnRange(uint16_t Start, uint16_t End);

// static void ShowImage(const uint16_t pImage[], uint16_t Size);


/**
 * @brief  LCD初始化，先点亮背光，之后复位等待唤醒
 * @param  None
 * @retval None
*/
void LCDTask_Init(void)
{
    // 对于LCD屏幕实例的初始化
    BackLightControl(1);
    Reset();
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

    //设置行范围
    SendCmd(0x2b);

    dataToSend[0] = 0x00;
    dataToSend[1] = 0x9b;
    dataToSend[2] = 0x00;
    dataToSend[3] = 0xa4;
    SendData(dataToSend, 4);

    //设置列范围
    SendCmd(0x2a);

    dataToSend[0] = 0x00;
    dataToSend[1] = 0x73;
    dataToSend[2] = 0x00;
    dataToSend[3] = 0x7c;
    SendData(dataToSend, 4);

    // 图像显示命令
    SendCmd(0x2c);
    /**
     * 在屏幕显示当中，填充图片的指令为0x2c，参数按照之前设置的RGB565格式（5+6+5=16位）。
     * 但是需要注意，stm32是小端储存，ST7789VI是大端储存，需要将高八位和第八位倒置。
     * 例如红色为 0b 1111 1000 0000 0000 = 0xF800,但是在写入的时候要倒置为00f8。
     */
    const uint16_t image[100] = {[0 ... 49] = 0x00f8, [50 ... 99] = 0xe007};//写入示例数据

    SendData((uint8_t *)image, 200);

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
    // 2.放置低电平持续5ms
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
    // SPI 发送信号 Data
    HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);
    // NSS = 1 取消片选（发送结束）
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);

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
// static void SetRowRange(uint16_t Start, uint16_t End)
// {

// }

/**
 * @brief  显示列的范围，在LCD屏幕中设置列边界显示图像，自上至下哪里开始哪里结束（传输线在最底端）
 * @param  Start - 开始显示图像的列
 * @param  End - 结束显示的列
 * @retval None
*/
// static void SetColumnRange(uint16_t Start, uint16_t End)
// {

// }


/**
 * @brief  显示图像，图像自左向右，自上而下填充色彩数据
 * @param  pImage[] - 要显示的图像数据，按照RGB565为16位并且高八位第八位对调适应stm32小端储存
 * @param  Size - 图像数据长度
 * @retval None
*/
// static void ShowImage(const uint16_t pImage[], uint16_t Size)
// {

// }

