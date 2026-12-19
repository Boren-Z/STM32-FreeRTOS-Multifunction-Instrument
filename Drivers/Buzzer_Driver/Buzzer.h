#ifndef BUZZER_H
#define BUZZER_H
#include "main.h"

typedef struct
{
    /* Configuration */
    GPIO_TypeDef*    GPIO_Port;
    uint16_t         GPIO_Pin;
} BuzzerHandle_TypeDef;


void Buzzer_Init(BuzzerHandle_TypeDef* BuzzerHandle);

void Buzzer_On(BuzzerHandle_TypeDef* BuzzerHandle);

void Buzzer_Off(BuzzerHandle_TypeDef* BuzzerHandle);

#endif // BUZZER_H