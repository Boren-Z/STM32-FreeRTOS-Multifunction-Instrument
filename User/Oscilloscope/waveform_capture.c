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

static uint16_t rawData[1024];      // Raw data

static float waveform[1024];        // Converted voltage values

TimerHandle_t xForceTriggerTimer;   // Handle of the force trigger software timer

static void vForceTriggerTimerCallBack(TimerHandle_t xTimer);
 
void Waveform_Capture_Init(void)
{
    HAL_TIM_Base_Start(&htim3);
    xForceTriggerTimer = xTimerCreate(  "Force Trigger Timer", 
                                        pdMS_TO_TICKS(100), 
                                        pdTRUE, 
                                        NULL, 
                                        vForceTriggerTimerCallBack);  // Create the software timer
    xTimerStart(xForceTriggerTimer, portMAX_DELAY);
}

// After the external interrupt fires, disable it, then the ADC data is transferred by DMA
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == OSC_TriggerADC_Pin) 
    {
        HAL_NVIC_DisableIRQ(OSC_TriggerADC_EXTI_IRQn);     // Disable the interrupt first to prevent another trigger during the capture
        HAL_ADC_Start_DMA(&hadc1, (uint32_t *)rawData, 1024);


        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xTimerResetFromISR(xForceTriggerTimer, &xHigherPriorityTaskWoken);// Reset the software timer from the current EXTI3 interrupt
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

// Callback after the ADC finishes the capture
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


        __HAL_GPIO_EXTI_CLEAR_FLAG(OSC_TriggerADC_Pin);         // Clear the old EXTI flag

        HAL_NVIC_ClearPendingIRQ(OSC_TriggerADC_EXTI_IRQn);// Clear the pending EXTI3 interrupt in the NVIC

        HAL_NVIC_EnableIRQ(OSC_TriggerADC_EXTI_IRQn);      // Restore the interrupt. Once a hidden bug that made the waveform trigger only once
    }
}


  
float *Waveform_Capture_GetWaveform(void)// Returns a pointer to the waveform array
{
    return waveform;
}

int Waveform_Capture_GetWaveformLength(void)
{
    return 1024;
}


static void vForceTriggerTimerCallBack(TimerHandle_t xTimer)
{
    HAL_NVIC_DisableIRQ(EXTI3_IRQn);// Disable the EXTI3 interrupt to avoid being interrupted while this code runs

    // Clear the old interrupt flags
    __HAL_GPIO_EXTI_CLEAR_FLAG(GPIO_PIN_3);
    HAL_NVIC_ClearPendingIRQ(EXTI3_IRQn);

    __HAL_GPIO_EXTI_GENERATE_SWIT(GPIO_PIN_3);   // Generate the EXTI interrupt by software

    HAL_NVIC_EnableIRQ(EXTI3_IRQn);         // Restore the EXTI3 interrupt


}


// Set the sampling rate
void Waveform_Capture_SetSamplingRate(uint32_t SamplingRate)
{
    if (SamplingRate > 500e3) SamplingRate = 500e3;

    uint32_t PSC = 0;
    uint32_t ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;// Explicit type cast

    while (ARR > (pow(2, 16) - 1)) // Upper limit of ARR for the STM32 timer
    {
        PSC ++;
        ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;
    }

    HAL_TIM_Base_Stop(&htim3);

    __HAL_TIM_SET_PRESCALER(&htim3, PSC);
    __HAL_TIM_SET_AUTORELOAD(&htim3, ARR);

    __HAL_TIM_SET_COUNTER(&htim3, 0);
    htim3.Instance->EGR = TIM_EGR_UG;   // Generate an update event immediately so that PSC takes effect at once

    HAL_TIM_Base_Start(&htim3);

}




uint32_t Waveform_Capture_GetSamplingRate(void)
{
    uint32_t PSC = htim3.Instance->PSC;
    uint32_t ARR = htim3.Instance->ARR;


    return (uint32_t)roundf(72.0e6f / (PSC + 1)/(ARR + 1));
}