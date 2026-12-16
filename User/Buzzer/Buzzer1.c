#include "FreeRTOS.h"
#include <string.h>
#include "Buzzer.h"
#include "Buzzer1.h"
#include "Buzzer_Task.h"
#include "semphr.h"

static BuzzerHandle_TypeDef buzzer1Handle;

void Buzzer1_Init(void)
{
    buzzer1Handle.GPIO_Port = BUZZER_GPIO_Port;
    
    buzzer1Handle.GPIO_Pin = BUZZER_Pin;

    buzzer1Handle.xBuzzerSemaphore = xSemaphoreCreateBinary();

    Buzzer_Init(&buzzer1Handle);
}


void Buzzer1_Scan(void)
{
    BuzzerScan(&buzzer1Handle);
}


/**
 *  只要你选择把共享状态(比如这个信号量)封装、隐藏在拥有者模块内部,
 *  那么任何外部触发,就必然要经过一层这样的"胶水"。
 *
 *  "胶水层"只在你坚持封装原则(数据私有、只能通过接口访问)的地方才会出现。
*/
void Buzzer1_Trigger(void)
{
    xSemaphoreGive(buzzer1Handle.xBuzzerSemaphore);
}