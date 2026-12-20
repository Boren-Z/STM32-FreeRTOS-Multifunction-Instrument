#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Buzzer1.h"
#include "buzzer_task.h"


static SemaphoreHandle_t xBuzzerSemaphore;

/**
 * @brief  Initialize the buzzer task. 
 * @param  None
 * @retval None
 */
void BuzzerTask_Init(void)
{
    xBuzzerSemaphore = xSemaphoreCreateCounting(10, 0);
}

/**
 * @brief  Trigger the buzzer. 
 * @param  None
 * @retval None
 */
void BuzzerTask_Trigger(void)
{
    xSemaphoreGive(xBuzzerSemaphore);
}


/**
 * @brief  Task body. 
 * @param  void *pvParameters
 * @retval None
 */
void vBuzzer_Task(void *pvParameters)
{
    Buzzer1_Init();


    for (;;) 
    {
        
        xSemaphoreTake(xBuzzerSemaphore, portMAX_DELAY);

        Buzzer1_On();
        vTaskDelay(pdMS_TO_TICKS(100));
        Buzzer1_Off();
    }
    
    vTaskDelete(NULL); // Delete the task if it ever exits the loop 
}


