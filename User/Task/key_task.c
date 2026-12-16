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
 * @brief  应用按钮任务，该任务用于检测按键状态，并在按键被按下时通过UART发送提示信息。
 * @param  pvParameters: 任务参数（未使用，如果需要传入参数，则以地址传入）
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

		// 延时10毫秒，避免任务占用过多CPU资源，同时也起到按键消抖的作用
		vTaskDelay(pdMS_TO_TICKS(10));							
	}
}



