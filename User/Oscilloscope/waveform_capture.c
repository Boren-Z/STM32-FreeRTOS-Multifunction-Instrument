#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "timers.h"
#include "main.h"
#include "dmm.h"
#include <math.h>
#include <stdint.h>


extern EventGroupHandle_t xEventGroupForLCD;

extern TIM_HandleTypeDef htim3;
extern ADC_HandleTypeDef hadc1;

static uint16_t rawData[1024];

static float waveform[1024];//换算之后的电压值，数据类型浮点

TimerHandle_t xForceTriggerTimer;//生成强制触发软件定时器句柄

static void vForceTriggerTimerCallBack(TimerHandle_t xTimer);
 
void Waveform_Capture_Init(void)
{
    HAL_TIM_Base_Start(&htim3);
    xForceTriggerTimer = xTimerCreate(  "Force Trigger Timer", 
                                        pdMS_TO_TICKS(100), 
                                        pdTRUE, 
                                        NULL, 
                                        vForceTriggerTimerCallBack);
    xTimerStart(xForceTriggerTimer, portMAX_DELAY);
}

//外部中断触发之后先禁用然后ADC通过dma搬运数据
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == OSC_TriggerADC_Pin) 
    {
        HAL_NVIC_DisableIRQ(OSC_TriggerADC_EXTI_IRQn);
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)rawData, 1024);


        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xTimerResetFromISR(xForceTriggerTimer, &xHigherPriorityTaskWoken);//在当下exti3中断中复位软件定时器
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

//ADC完成采集之后的回调函数
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance == ADC1) 
    {
        float Vdda = DMM_GetDataFromISR().Vdda;

        for (int i = 0; i<1024; i++) 
        {   

            waveform[i] = rawData[i]/ 4095.0f * Vdda * 2.0f - 2.5f;
        
        }
        
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;


        xEventGroupSetBitsFromISR(xEventGroupForLCD, WAVEFORM_PANEL_RAPAINT_BIT, &xHigherPriorityTaskWoken);

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);


        __HAL_GPIO_EXTI_CLEAR_FLAG(OSC_TriggerADC_Pin);         //清除旧的标志为

        HAL_NVIC_ClearPendingIRQ(OSC_TriggerADC_EXTI_IRQn);//清除EXTI3中断标志位

        HAL_NVIC_EnableIRQ(OSC_TriggerADC_EXTI_IRQn);      //曾经的隐秘bug，导致波形只触发一次
    }
           //中断恢复
}


  
float *Waveform_Capture_GetWaveform(void)//指针函数返回数组
{
    return waveform;
}

int Waveform_Capture_GetWaveformLength(void)
{
    return 1024;
}


static void vForceTriggerTimerCallBack(TimerHandle_t xTimer)
{
    HAL_NVIC_DisableIRQ(EXTI3_IRQn);//关闭exti3中断，放置代码执行期间被打断。

    //清除旧有终端标志
    __HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
    HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

    __HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3);   //使用软件方式产生exti中断

    HAL_NVIC_EnableIRQ(EXTI3_IRQn);         //恢复EXTI3中断


}





//采样率设置
void Waveform_Capture_SetSamplingRate(uint32_t SamplingRate)
{
    if (SamplingRate > 500e3) SamplingRate = 500e3;

    uint32_t PSC = 0;
    uint32_t ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;//强制类型转换

    while (ARR > (pow(2, 16) - 1)) //定时器最大ARR不能超过16位的这个数值
    {
        PSC ++;
        ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;
    }

    HAL_TIM_Base_Stop(&htim3);

    __HAL_TIM_SET_PRESCALER(&htim3, PSC);
    __HAL_TIM_SET_AUTORELOAD(&htim3, ARR);

    __HAL_TIM_SET_COUNTER(&htim3, 0);
    htim3.Instance->EGR = TIM_EGR_UG;   // 立刻生成更新事件，让 PSC 马上生效

    HAL_TIM_Base_Start(&htim3);

}




uint32_t Waveform_Capture_GetSamplingRate(void)
{
    uint32_t PSC = htim3.Instance->PSC;
    uint32_t ARR = htim3.Instance->ARR;


    return (uint32_t)roundf(72.0e6f / (PSC + 1)/(ARR + 1));
}