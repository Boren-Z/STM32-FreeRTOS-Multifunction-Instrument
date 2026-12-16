#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef keyUPHandle;

static void Key_UP_Callback(void);


/**
 * @brief  初始化按键UP的硬件配置
 * @note   该函数设置按键UP的GPIO端口和引脚号，并将按键UP的回调函数指针绑定到keyUPHandle结构体中。
 * @param  None
 * @retval None
 */
void Key_Up_Init(void)
{
    keyUPHandle.GPIO_Pin = KEY_UP_Pin;
    keyUPHandle.GPIO_Port = KEY_UP_GPIO_Port;
    keyUPHandle.KeyCallback = Key_UP_Callback;
    Key_Init(&keyUPHandle);
}


void Key_Up_Scan(void)
{
    Key_Scan(&keyUPHandle);
}

/**
 * @brief  按键UP的回调函数，当按键UP被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键UP被按下。
 * @retval None
 */
static void Key_UP_Callback(void)
{
// 	extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
// 	HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_UP Clicked.\n", 
// 	strlen("KEY_UP Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成

    BuzzerTask_Trigger();
    
    SignalGeneratorPanel_Adjust(1);

    Scale_Panel_Adjust(1);

    Vernier_Panel_Adjust(1);
}



