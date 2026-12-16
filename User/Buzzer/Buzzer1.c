#include "FreeRTOS.h"
#include <string.h>
#include "Buzzer.h"
#include "Buzzer_Task.h"
#include "semphr.h"

static BuzzerHandle_TypeDef buzzer1Handle;// instance handle for buzzer

void Buzzer1_Init(void)
{
    buzzer1Handle.GPIO_Port = Buzzer_GPIO_Port;
    
    buzzer1Handle.GPIO_Pin = Buzzer_Pin;

    buzzer1Handle.xBuzzerSemaphore = xSemaphoreCreateBinary();

    Buzzer_Init(&buzzer1Handle);
}


void Buzzer1_Scan(void)
{
    BuzzerScan(&buzzer1Handle);
}


// Buzzer1.c，新增这个函数
void Buzzer1_Trigger(void)
{
    xSemaphoreGive(buzzer1Handle.xBuzzerSemaphore);
}