#include "main.h"
#include "stm32f103xe.h"
#include "stm32f1xx_hal_adc.h"
#include "stm32f1xx_hal_cortex.h"
#include "stm32f1xx_hal_gpio.h"
#include "stm32f1xx_hal_tim.h"
#include "stm32f1xx_it.h"
#include <stdint.h>

extern TIM_HandleTypeDef htim3;
extern ADC_HandleTypeDef hadc1;

static uint16_t rawData[1024];

 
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
        __HAL_GPIO_EXTI_CLEAR_FLAG(OSC_TriggerADC_Pin);//清除旧的标志为

        HAL_NVIC_ClearPendingIRQ(OSC_TriggerADC_EXTI_IRQn);//清除EXTI3中断标志位
    }

    HAL_NVIC_EnableIRQ(OSC_TriggerADC_Pin);//中断恢复
}
