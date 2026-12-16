#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Buzzer1.h"
#include "buzzer_task.h"


static SemaphoreHandle_t xBuzzerSemaphore;

/**
 * @brief  创建蜂鸣器任务对外的通信对象，必须在调度器启动前于 main 中调用。
 * @note   信号量会被按键任务（Give）和蜂鸣器任务（Take）同时访问，
 *         而按键任务优先级更高、会先运行，所以不能等蜂鸣器任务自己创建。
 *         只被本任务使用的东西（如 Buzzer1 硬件初始化）仍放在任务开头。
 */

void BuzzerTask_Init(void)
{
    // xBuzzerSemaphore = xSemaphoreCreateBinary();
    xBuzzerSemaphore = xSemaphoreCreateCounting(10, 0);
}

void BuzzerTask_Trigger(void)
{
    xSemaphoreGive(xBuzzerSemaphore);
}



void vBuzzer_Task(void *pvParameters)
{
    Buzzer1_Init();


    for (;;) 
    {
        
        xSemaphoreTake(xBuzzerSemaphore, portMAX_DELAY);
        // for (int i=0; i<5; i++) 
        // {
        //     Buzzer1_On();
        //     vTaskDelay(pdMS_TO_TICKS(100));
        //     Buzzer1_Off();
        //     vTaskDelay(pdMS_TO_TICKS(1000));
        // }

        Buzzer1_On();
        vTaskDelay(pdMS_TO_TICKS(100));
        Buzzer1_Off();
    }
    
    vTaskDelete(NULL); // Delete the task if it ever exits the loop (it shouldn't)
}


