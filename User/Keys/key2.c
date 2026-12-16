#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"


static KeyHandle_TypeDef key2Handle;

static void Key2Callback(void);


void Key2_Init(void)
{
    key2Handle.GPIO_Pin = KEY2_Pin;
    key2Handle.GPIO_Port = KEY2_GPIO_Port;
    key2Handle.KeyCallback = Key2Callback;
    Key_Init(&key2Handle);
}


void Key2_Scan(void)
{
    Key_Scan(&key2Handle);
}

/**
 * @brief  按键2的回调函数，当按键2被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键2被按下。
 * @retval None
 */
static void Key2Callback(void)
{
// 	extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
// 	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY2 Clicked.\n", 
// 	strlen("KEY2 Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成

    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Select();
    Vernier_Panel_Deselect();
}


