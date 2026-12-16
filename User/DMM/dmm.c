/*
 * dmm.c —— 数字万用表（DMM）测量模块
 *
 * 整体工作流程：
 *   1. TIM2 每 100ms 溢出一次，产生 TRGO 触发信号（7200分频 × 1000计数 / 72MHz = 0.1s）
 *   2. TRGO 触发 ADC1 注入组对 ADC_IN9（PB1）做一次转换，全程由硬件完成，不占用CPU
 *   3. 转换完成后进入 ADC 中断，HAL 库调用 HAL_ADCEx_InjectedConvCpltCallback()
 *   4. 回调函数把结果换算成电压，覆写进"邮箱"（长度为1的队列）
 *   5. LCD 任务每 200ms 调用 DMM_GetData() 偷看一眼邮箱，取出最新数据显示
 *
 * 为什么用"邮箱"而不是普通队列：
 *   普通队列存满后新数据就写不进去了；邮箱只存一个数据，新数据直接覆盖旧数据，
 *   读取时用 Peek 只看不取，所以任何时候读到的都是"最新的一次测量结果"。
 */

#include "main.h"
#include "FreeRTOS.h"
#include "portmacro.h"
#include "projdefs.h"
#include "stm32f103xe.h"
#include "stm32f1xx_hal_adc.h"
#include "stm32f1xx_hal_adc_ex.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#include "task.h"
#include "queue.h"
#include "lcd_task.h"
#include "event_groups.h"
#include "dmm.h"
#include "main.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>


// 邮箱句柄：长度为1的队列，在中断里写入（生产者），在LCD任务里读取（消费者）
// static：只在本文件内可见，外部只能通过 DMM_GetData() 访问，避免被别的文件误改
static QueueHandle_t xMailboxForDMM;

// 使用main.c中由CubeMX初始化好的句柄，不能自己新定义（新定义的句柄是空的，Instance为NULL）
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;


static uint8_t DMM_GetRange(void);
static float DMM_GetValue(uint8_t Range, float V_ADC);


/*
 * @brief: 初始化DMM模块
 * @Boren-Z
*/
// 注意：本函数在 main() 中、vTaskStartScheduler() 之前调用。
// 调用前 MX_ADC1_Init() 和 MX_TIM2_Init() 必须已经执行完，否则句柄还没有初始化。
void DMM_Init(void)
{
    // 创建邮箱：队列长度为1，每个元素是一个 DMM_Data_t 结构体
    // 必须在启动ADC之前创建，否则第一次中断到来时邮箱句柄还是NULL
    xMailboxForDMM = xQueueCreate(1, sizeof(DMM_Data_t));
    /*
     * HAL_ADC   [Ex]  _  [Injected]     Start   [_IT / _DMA]
     *  模块     扩展        注入组       动作      工作方式
     * 扩展一般意味着采取注入组。
    */
    // ① ADC自校准：F1系列ADC内部有误差，上电后校准一次可以提高精度
    //    必须在ADC启动转换之前做（此时ADC处于关闭状态）
    HAL_ADCEx_Calibration_Start(&hadc1);

    // ② 以"中断方式"启动注入组：
    //    - 打开ADC，并使能"注入组转换完成中断"（JEOC）
    //    - CubeMX里注入组配置为外部触发（TIM2 TRGO），所以这里调用后不会马上转换，
    //      而是等待TIM2的触发信号
    HAL_ADCEx_InjectedStart_IT(&hadc1);

    // ③ 启动TIM2计数（只计数，不开定时器中断）
    //    每次溢出产生一个TRGO信号，自动触发一次ADC注入组转换
    //    放在最后启动：保证ADC已经准备好，第一次触发不会丢
    HAL_TIM_Base_Start(&htim2);

}

/*
 * @作用：获取数字万用表挡位信息。
 * @返回 0 -- 50 V; 1 -- 10  V; 2 -- 2    V; 3 -- 1k Ω; 4 -- 10k Ω; 5 -- 100k Ω; 6 -- 1M Ω;
*/
static uint8_t DMM_GetRange(void)
{
    if (HAL_GPIO_ReadPin(Voltage_50V_GPIO_Port, Voltage_50V_Pin) == GPIO_PIN_SET) 
    {
        return 0;   // 50 V
    }
    else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13) == GPIO_PIN_SET)
    {
        return 1;   // 10 V
    }
    else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14) == GPIO_PIN_SET) 
    {
        return 2;   //  2 V
    }
    else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_7) == GPIO_PIN_SET) 
    {
        return 6;   // 1 MΩ
    }
    else if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_6) == GPIO_PIN_SET)
    {
        return 5;   //100 kΩ
    }
    else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET) 
    {
        return 4;   //10 kΩ
    }
    else
    {
        return 3;   // 1 kΩ
    }

}


static float DMM_GetValue(uint8_t Range, float V_ADC)
{
    if (Range <=2 )
    {
        const float R1[] = {960.0e3f, 800.0e3f, 0.0f};
        const float R2[] = {40.0e3f, 200.0e3f, 1.0e6f};

        float V_IN = (2.0f *V_ADC - 2.0f) * (R1[Range] + R2[Range]) / R2[Range];

        return V_IN;
    }
    else
    {
        const float R3[] = {200.0f, 2.0e3f, 20.0e3f, 200.0e3f};

        float R4 = (2.0f * V_ADC - 2.0f) / (4.5f - 2.0f * V_ADC) * R3[Range-3];

        float R_IN = R4 * 1.0e6f / (1.0e6f - R4);

        return R_IN;
    }

}


/*
 * @brief: 获取挡位的测量结果
 *@Boren-Z
*/
// 供LCD任务调用，返回最新的测量结果
// 如果还没有任何测量结果（邮箱为空），返回全0的数据（Range=0，Value=0）
DMM_Data_t DMM_GetData(void)
{
    // 先清零：如果邮箱为空，xQueuePeek 不会修改 data，返回的就是这里的默认值
    DMM_Data_t data = {0};

    // Peek（偷看）：读取邮箱中的数据，但不把它取出来，数据仍然留在邮箱里
    // 第3个参数是等待时间：0表示不等待，邮箱为空就立即返回
    xQueuePeek(xMailboxForDMM, &data, 0);// 完全不需要等待，只看一眼。

    return data;
}



// ADC注入组转换完成回调函数
// 调用链：ADC转换完成 → ADC1_2_IRQHandler()（stm32f1xx_it.c）
//                     → HAL_ADC_IRQHandler(&hadc1)（HAL库判断中断类型并清除标志位）
//                     → HAL_ADCEx_InjectedConvCpltCallback()（本函数）
// HAL库中有一个同名的 __weak 空函数，这里重新定义后会覆盖它。
// 函数名必须一字不差，写错了编译不会报错，但本函数永远不会被调用。
// 注意：本函数运行在中断上下文中
//   - 只能调用带 FromISR 后缀的 FreeRTOS API
//   - 不能有任何阻塞或耗时操作，要尽快执行完
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{

    if (hadc->Instance == ADC1) // 如果传入到实例中的句柄的确属于ADC1，则获取转换结果。
    {

        DMM_Data_t data = {0};
        // 有没有唤醒更高优先级的任务？
        // "回执单"：用来接收API返回的信息——这次写邮箱有没有唤醒一个比当前被打断的任务优先级更高的任务。
        // 必须初始化为 pdFALSE：API只会把它改成 pdTRUE，从不会改回 pdFALSE
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        // 计算ADC_IN9的电压
        // 读取注入组第1个通道的转换结果（JDR1寄存器），12位ADC，范围 0~4095
        // 电压 = 读数 / 4095 × 参考电压3.3V
        // 4095.0f 带 f 后缀：按 float 计算，避免整数除法把结果截断成0
        
        float Vdda = 4095.0f / HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_2) * 1.20f;

        float V_DMM = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1) / 4095.0f * Vdda;

        float V_Pwr = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_3) / 4095.0f * Vdda * 13.0f;

        float V_trigger = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_4) / 4095.0f * Vdda * 2.0f - 2.5f;

        // 把原始数据直接覆写入邮箱

        data.Range = DMM_GetRange(); // 50 V 电压档
        data.Value = DMM_GetValue(data.Range, V_DMM); //
        data.Vdda  = Vdda;
        data.Vpwr  = V_Pwr;

        data.Vtrigger =  V_trigger;
        // 覆写邮箱：不管邮箱里有没有旧数据，都直接用新数据覆盖，永远不会失败
        // 第3个参数传地址：如果写入唤醒了更高优先级的任务，API会把回执单改成 pdTRUE
        xQueueOverwriteFromISR(xMailboxForDMM, &data, &xHigherPriorityTaskWoken);

        extern EventGroupHandle_t xEventGroupForLCD;

        xEventGroupSetBitsFromISR(xEventGroupForLCD, DMM_LABEL_RAPAINT_BIT | PWR_LABEL_RAPAINT_BIT | WAVEFORM_PANEL_RAPAINT_BIT,&xHigherPriorityTaskWoken);


        // 根据回执单决定是否切换任务：
        //   pdTRUE  → 挂起PendSV中断，本中断退出后立即切换到被唤醒的高优先级任务
        //   pdFALSE → 什么都不做，中断退出后回到原来被打断的任务
        // 目前LCD任务用 xQueuePeek(..., 0) 读取，不会阻塞等待邮箱，所以这里实际上总是 pdFALSE。
        // 保留这一行是固定写法：以后如果有任务阻塞等待这个邮箱，代码不用改也是对的。
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}





DMM_Data_t DMM_GetDataFromISR(void)
{
    {
    // 先清零：如果邮箱为空，xQueuePeek 不会修改 data，返回的就是这里的默认值
    DMM_Data_t data = {0};

    // Peek（偷看）：读取邮箱中的数据，但不把它取出来，数据仍然留在邮箱里
    // 第3个参数是等待时间：0表示不等待，邮箱为空就立即返回
    xQueuePeekFromISR(xMailboxForDMM, &data);// 完全不需要等待，只看一眼。

    return data;
}
}

