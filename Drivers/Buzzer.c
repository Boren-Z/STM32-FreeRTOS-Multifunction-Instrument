#include "FreeRTOS.h"
#include "main.h"
#include "Buzzer.h"
#include "semphr.h"

/*
    Driver layer for buzzer, for future multi-instances.
    By concluding the unamious beahaviour from one catagory item by pointer, then instense concrete individual to realize it.
*/



void Buzzer_Init(BuzzerHandle_TypeDef* buzzerHandle)
 {
    HAL_GPIO_WritePin(buzzerHandle->GPIO_Port,buzzerHandle->GPIO_Pin,GPIO_PIN_RESET);
 }



void BuzzerScan(BuzzerHandle_TypeDef* buzzerHandle)
{
    xSemaphoreTake(buzzerHandle->xBuzzerSemaphore, portMAX_DELAY);

        for(int i=0; i< 5; i++)
        {
            HAL_GPIO_WritePin(buzzerHandle->GPIO_Port,buzzerHandle->GPIO_Pin,GPIO_PIN_SET);
            vTaskDelay(pdMS_TO_TICKS(150)); // Beep for 1 second
            HAL_GPIO_WritePin(buzzerHandle->GPIO_Port,buzzerHandle->GPIO_Pin,GPIO_PIN_RESET);
            vTaskDelay(pdMS_TO_TICKS(150)); // Wait for 1 second
        }
        
}

