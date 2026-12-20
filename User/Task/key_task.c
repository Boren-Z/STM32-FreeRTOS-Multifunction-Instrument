#include "main.h"
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "key_task.h"
#include "Key.h"
#include "key1.h"
#include "key2.h"
#include "key3.h"
#include "key4.h"
#include "key_up.h"
#include "key_down.h"

/**
 * @brief  Application key task. Checks the key states and performs an action when a key is released.
 * @param  pvParameters: task parameter (unused; pass by address if a parameter is needed)
 * @retval None
 */
void vKey_Task(void *pvParameters)
{
	Key1_Init();
	Key2_Init();
	Key3_Init();
	Key4_Init();
	Key_Up_Init();
	Key_Down_Init();
	
	extern UART_HandleTypeDef huart1;
	HAL_UART_Transmit(&huart1, (const uint8_t *)"KeyTask Started.\n", strlen("KeyTask Started.\n"), HAL_MAX_DELAY);

	for(;;)
	{
		Key1_Scan();
		Key2_Scan();
		Key3_Scan();
		Key4_Scan();
		Key_Up_Scan();
		Key_Down_Scan();

		// Delay 10 ms to keep the task from using too much CPU time; this also debounces the keys
		vTaskDelay(pdMS_TO_TICKS(10));							
	}
}



