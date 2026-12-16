#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"


static KeyHandle_TypeDef key1Handle;

static void Key1Callback(void);


void Key1_Init(void)
{
    key1Handle.GPIO_Pin = KEY1_Pin;
    key1Handle.GPIO_Port = KEY1_GPIO_Port;
    key1Handle.KeyCallback = Key1Callback;
    Key_Init(&key1Handle);
}


void Key1_Scan(void)
{
    Key_Scan(&key1Handle);
}

/**
 * @brief  按键1的回调函数，当按键1被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键1被按下。
 * @retval None
 */
static void Key1Callback(void)
{

	// extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
	// HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY1 Clicked.\n", 
	// strlen("KEY1 Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成
    BuzzerTask_Trigger();
    Run_Type_Panel_Select();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Deselect();
    Vernier_Panel_Deselect();
}

