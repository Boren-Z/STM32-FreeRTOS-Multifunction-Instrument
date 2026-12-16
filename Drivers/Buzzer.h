#ifndef BUZZER_H
#define BUZZER_H
#include "semphr.h"
#include "main.h"

typedef struct
{
    GPIO_TypeDef*    GPIO_Port;
    uint16_t         GPIO_Pin;

    
    SemaphoreHandle_t xBuzzerSemaphore;

} BuzzerHandle_TypeDef;


void Buzzer_Init(BuzzerHandle_TypeDef* buzzerHandle);

void BuzzerScan(BuzzerHandle_TypeDef* buzzerHandle);


#endif // BUZZER_H