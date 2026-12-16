#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "main.h"
#include "dmm.h"


extern EventGroupHandle_t xEventGroupForLCD;

extern TIM_HandleTypeDef htim3;
extern ADC_HandleTypeDef hadc1;

static uint16_t rawData[1024];

static float waveform[1024];//换算之后的电压值，数据类型浮点
 
void Waveform_Capture_Init(void)
{
    HAL_TIM_Base_Start(&htim3);
}
//外部中断触发之后先禁用然后ADC通过dma搬运数据
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == OSC_TriggerADC_Pin) 
    {
        HAL_NVIC_DisableIRQ(OSC_TriggerADC_EXTI_IRQn);
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)rawData, 1024);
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



float *Waveform_Capture_GetWaveform(void)
{
    return waveform;
}

int Waveform_Capture_GetWaveformLength(void)
{
    return 1024;
}


