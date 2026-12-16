#include "Buzzer.h"
#include "Buzzer1.h"
#include "main.h"

static BuzzerHandle_TypeDef buzzer1Handle;

void Buzzer1_Init(void)
{
    buzzer1Handle.GPIO_Port = BUZZER_GPIO_Port;
    buzzer1Handle.GPIO_Pin = BUZZER_Pin;
    Buzzer_Init(&buzzer1Handle);
}



void Buzzer1_On(void) 
{
    Buzzer_On(&buzzer1Handle);
}

void Buzzer1_Off(void) 
{
    Buzzer_Off(&buzzer1Handle);
}
