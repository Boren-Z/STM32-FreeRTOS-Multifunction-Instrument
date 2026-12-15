/*
 * key_task.c
 *
 *  Created on: Jun 24, 2026
 *      Author: liuyu
 */

#include "main.h"
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"

void KeyTask(void *pvParameters)
{
	GPIO_PinState previous = GPIO_PIN_SET;
	GPIO_PinState current = GPIO_PIN_SET;

	for(;;)
	{
		current = HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin);

		if(previous == GPIO_PIN_RESET && current == GPIO_PIN_SET)
		{
			extern UART_HandleTypeDef huart1;

			HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", strlen("KEY1 Clicked.\n"), HAL_MAX_DELAY);
		}

		previous = current;

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}
