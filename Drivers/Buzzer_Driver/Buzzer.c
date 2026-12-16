#include "Buzzer.h"


/**
 * @brief 驱动的作用只在于，这一类的硬件具体能做什么，初始化哪些引脚和端口？
 */

void Buzzer_Init(BuzzerHandle_TypeDef* BuzzerHandle)
{
    Buzzer_Off(BuzzerHandle);
}

void Buzzer_On(BuzzerHandle_TypeDef* BuzzerHandle)
{
    HAL_GPIO_WritePin(BuzzerHandle->GPIO_Port, BuzzerHandle->GPIO_Pin, GPIO_PIN_SET);
}

void Buzzer_Off(BuzzerHandle_TypeDef* BuzzerHandle)
{
    HAL_GPIO_WritePin(BuzzerHandle->GPIO_Port, BuzzerHandle->GPIO_Pin, GPIO_PIN_RESET);
}
