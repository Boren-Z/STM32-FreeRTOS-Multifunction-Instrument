#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef key3Handle;

static void Key3Callback(void);


void Key3_Init(void)
{
    key3Handle.GPIO_Pin = KEY3_Pin;
    key3Handle.GPIO_Port = KEY3_GPIO_Port;
    key3Handle.KeyCallback = Key3Callback;
    Key_Init(&key3Handle);
}


void Key3_Scan(void)
{
    Key_Scan(&key3Handle);
}

/**
 * @brief  按键3的回调函数，当按键3被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键3被按下。
 * @retval None
 */
static void Key3Callback(void)
{
// 	extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
// 	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY3 Clicked.\n", 
// 	strlen("KEY3 Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成

    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Deselect();
    Vernier_Panel_Select();
}

