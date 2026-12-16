#include "FreeRTOS.h"
#include "main.h"
#include "Buzzer.h"
#include "Buzzer1.h"
#include "portmacro.h"
#include "stm32f1xx.h"
#include "stm32f1xx_hal_gpio.h"
#include "task.h"
#include "semphr.h"
#include "buzzer_task.h"





void vBuzzer_Task(void *pvParameters)
{
    Buzzer1_Init();

    for (;;) 
    {
        Buzzer1_Scan();
    }
    
    vTaskDelete(NULL); // Delete the task if it ever exits the loop (it shouldn't)
}


