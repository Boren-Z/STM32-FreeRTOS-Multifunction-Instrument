
#include "main.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>


static void BackLightControl(uint8_t on);

static void Reset(void);

void LCDTask_Init(void)
{
    BackLightControl(1);
    Reset();
}



/**
 * @brief  控制ST7789VI型号LCD屏幕背光
 * @param  uint8_t on 外部作用，启动背光的trigger
 * @retval None
*/
static void BackLightControl(uint8_t on)
{
    HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}


static void Reset(void)
{
    HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, GPIO_PIN_RESET);
    HAL_Delay(5);
}
