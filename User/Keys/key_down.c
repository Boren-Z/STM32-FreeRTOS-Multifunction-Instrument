#include <string.h>
#include "buzzer_task.h"
#include "Key.h"
#include "signalgenerator_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef keyDOWNHandle; // 按键DOWN的句柄，包含按键的GPIO端口和引脚号，以及按键回调函数指针

static void Key_DOWN_Callback(void);// 按键DOWN的回调函数声明，用于处理按键DOWN被按下的事件

/**
 *  @brief  针对特定的实例（VAR_IN_OUT），将一个个在任务中需要执行的动作（初始化配置参数，循环中的扫描操作）作为具体任务在实例中实现。
 *  @note   通过将这些动作封装在一个个实例中，形成了一个个独立的任务，每个任务都可以独立地执行自己的动作。
 *          这种设计方式的好处是，每个任务都可以独立地执行自己的动作，而不需要依赖其他任务的执行顺序，从而提高了系统的灵活性和可扩展性。
 *          通过将动作封装在实例中，还可以实现对动作的复用和共享，从而减少了代码的冗余和重复，提高了代码的可维护性和可读性。
 *          这种设计方式也符合面向对象编程的思想，将数据和行为封装在一个个实例中，实现了数据与行为的复合体设计，从而提高了系统的可扩展性和可维护性。
 */

/** 
 * @brief  初始化按键DOWN的硬件配置
 * @note   该函数设置按键DOWN的GPIO端口和引脚号，并将按键DOWN的回调函数指针绑定到keyDOWNHandle结构体中。
 * @param  None
 * @retval None
 */
void Key_Down_Init(void)
{
    keyDOWNHandle.GPIO_Pin      = KEY_DOWN_Pin;
    keyDOWNHandle.GPIO_Port     = KEY_DOWN_GPIO_Port;
    keyDOWNHandle.KeyCallback   = Key_DOWN_Callback;
    Key_Init(&keyDOWNHandle);
}


/** 
 * @brief  初始化按键DOWN的硬件配置
 * @note   该函数设置按键DOWN的GPIO端口和引脚号，并将按键DOWN的回调函数指针绑定到keyDOWNHandle结构体中。
 * @param  None
 * @retval None
 */
void Key_Down_Scan(void)
{
    Key_Scan(&keyDOWNHandle);
}

/**
 * @brief  按键DOWN的回调函数，当按键DOWN被按下时调用。
 * @note   该函数通过UART发送提示信息，告知用户按键DOWN被按下。
 * @retval None
 */
static void Key_DOWN_Callback(void)
{
	// extern UART_HandleTypeDef huart1; // 声明外部UART句柄，用于发送数据
	// HAL_UART_Transmit(&huart1, (const uint8_t *)"KEY_DOWN Clicked.\n", 
	// strlen("KEY_DOWN Clicked.\n"), HAL_MAX_DELAY); // 通过UART发送提示信息，阻塞直到发送完成


    BuzzerTask_Trigger();
    SignalGeneratorPanel_Adjust(-1);
    Scale_Panel_Adjust(-1);
    Vernier_Panel_Adjust(-1);

}


