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


static QueueHandle_t xMailboxForDMM;// Mailbox handle

// Handles initialized by CubeMX
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim2;


static uint8_t DMM_GetRange(void);
static float DMM_GetValue(uint8_t Range, float V_ADC);

/**
 * @brief  Initialize the DMM module.
 * @param  None
 * @retval None
 */
void DMM_Init(void)
{
    xMailboxForDMM = xQueueCreate(1, sizeof(DMM_Data_t)); // Create the mailbox
    // ADC self-calibration
    HAL_ADCEx_Calibration_Start(&hadc1);
    // injected group 
    HAL_ADCEx_InjectedStart_IT(&hadc1);

    HAL_TIM_Base_Start(&htim2);

}

/**
 * @brief  Get the selected range of the digital multimeter.
 * @param  None
 * @retval 0 -- 50 V; 1 -- 10 V; 2 -- 2 V; 3 -- 1 kΩ; 4 -- 10 kΩ; 5 -- 100 kΩ; 6 -- 1 MΩ;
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
        return 5;   // 100 kΩ
    }
    else if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_15) == GPIO_PIN_SET) 
    {
        return 4;   // 10 kΩ
    }
    else
    {
        return 3;   // 1 kΩ
    }

}

/**
 * @brief  Get the measurement of the digital multimeter. Different resistor configurations
 *         set the voltage or resistance interval measured in each range.
 * @param  uint8_t Range
 * @param  float V_ADC
 * @retval Input voltage V_IN or resistance R_IN
 */
static float DMM_GetValue(uint8_t Range, float V_ADC)
{
    if (Range <= 2)
    {   // The resistor configuration sets the interval through the voltage drop
        const float R1[] = {960.0e3f, 800.0e3f, 0.0f};
        const float R2[] = {40.0e3f , 200.0e3f, 1.0e6f};
        // Formula derived from the schematic
        float V_IN = (2.0f * V_ADC - 2.0f) * (R1[Range] + R2[Range]) / R2[Range];

        return V_IN;
    }
    else
    {
        const float R3[] = {200.0f, 2.0e3f, 20.0e3f, 200.0e3f};

        // Formula derived from the schematic
        float R4 = (2.0f * V_ADC - 2.0f) / (4.5f - 2.0f * V_ADC) * R3[Range-3];
        float R_IN = R4 * 1.0e6f / (1.0e6f - R4);
        return R_IN;
    }

}

/**
 * @brief  Get the measurement of the selected range, for tasks such as the LCD task. Returns the
 *         latest result, or all zeros if there is no result yet (the mailbox is empty).
 * @param  None
 * @retval DMM_Data_t data packet
 */
DMM_Data_t DMM_GetData(void)
{
    // returned unchanged if the mailbox empty
    DMM_Data_t data = {0};

    // Read the data 
    xQueuePeek(xMailboxForDMM, &data, 0);// 0: do not wait

    return data;
}


/**
 * @brief  ADC injected group conversion complete callback.
 * @param  hadc: ADC handle
 * @retval None
 */
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef* hadc)
{

    if (hadc->Instance == ADC1) 
    {

        DMM_Data_t data = {0};
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;  // Set to pdTRUE by the API if a higher priority task is woken

        float Vdda = 4095.0f / HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_2) * VREFINT;                // analog supply voltage
        float V_DMM = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1) / 4095.0f * Vdda;
        float V_Pwr = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_3) / 4095.0f * Vdda * 13.0f;          // Regulated power supply output
        float V_trigger = HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_4) / 4095.0f * Vdda * 2.0f - 2.5f;// Oscilloscope trigger

        data.Range = DMM_GetRange(); 
        data.Value = DMM_GetValue(data.Range, V_DMM);
        data.Vdda  = Vdda;

        data.Vpwr  = V_Pwr;

        data.Vtrigger =  V_trigger;

        // Replacing any older result
        // the API sets it to pdTRUE if wakes a higher priority task
        xQueueOverwriteFromISR(xMailboxForDMM, &data, &xHigherPriorityTaskWoken);

        extern EventGroupHandle_t xEventGroupForLCD;
        xEventGroupSetBitsFromISR(xEventGroupForLCD, DMM_LABEL_RAPAINT_BIT | PWR_LABEL_RAPAINT_BIT | WAVEFORM_PANEL_RAPAINT_BIT,&xHigherPriorityTaskWoken);

        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);// Switch tasks if the flag was set
    }
}


DMM_Data_t DMM_GetDataFromISR(void)
{
    {
    DMM_Data_t data = {0};
    xQueuePeekFromISR(xMailboxForDMM, &data);

    return data;
}
}

