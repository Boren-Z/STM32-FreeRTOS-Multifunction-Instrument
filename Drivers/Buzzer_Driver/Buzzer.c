#include "Buzzer.h"

/**
  * @brief  The role of a driver is simply to define what a specific kind of hardware can do,
  *         using the port and pin given by the handle.
  */

/**
  * @brief  Initialize a buzzer. The buzzer is off when nothing triggers it.
  * @param  BuzzerHandle_TypeDef* BuzzerHandle
  * @retval None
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

