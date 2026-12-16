#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef key4Handle;

static void Key4Callback(void);


void Key4_Init(void)
{
    key4Handle.GPIO_Pin = KEY4_Pin;
    key4Handle.GPIO_Port = KEY4_GPIO_Port;
    key4Handle.KeyCallback = Key4Callback;
    Key_Init(&key4Handle);
}


void Key4_Scan(void)
{
    Key_Scan(&key4Handle);
}

/**
 * @brief  按键4的回调函数，当按键4被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键4被按下。
 * @retval None
 */
static void Key4Callback(void)
{
// 	extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
// 	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY4 Clicked.\n", 
// 	strlen("KEY4 Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成

    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Select();

    Scale_Panel_Deselect();
    Vernier_Panel_Deselect();
}

