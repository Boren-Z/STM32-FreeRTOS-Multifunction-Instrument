#include "main.h"
#include <string.h>
#include <stdio.h>
#include "Key.h"


/*
    在初始的开发过程中，可以先尝试完成一个按键的功能实现。然后通过一个具体实现的逻辑，抽象出一个通用的函数。
    一般来说，对于每个任务，如同当时裸机任务的main函数一样，都是开始初始化之后，进入一个无限循环。
    在freertos当中，对于每个任务都是一个小的无限循环，任务的调度是由freertos来完成的。
    每个任务都是一个独立的线程，freertos会根据任务的优先级和状态来调度任务的执行。
    之后，将初始化过程与无限循环内部的过程抽象出来，大致分为参数，执行以及状态三大部分。
    参数和状态通过机构题抽象话，执行的具体函数通过回调函数指针来加入到结构题当中（回调函数指针的声明其实是自定义的）。
*/

/*第一步：前一个时刻按钮的状态与当前时刻按钮的状态*/

/** 
 * @brief  初始化按键硬件配置
 * @param  KeyHandle_TypeDef* keyHandle: 按键句柄，包含按键的GPIO端口和引脚号
 * @retval None
 */
void Key_Init(KeyHandle_TypeDef* keyHandle)
{
    keyHandle->previous = GPIO_PIN_SET;	// 初始化前一个按键状态为未按下
    keyHandle->current = GPIO_PIN_SET; 	// 初始化当前按键状态为未按下
}

/**
 * @brief  扫描按键状态
 * @param  KeyHandle_TypeDef* keyHandle: 按键句柄，包含按键的GPIO端口和引脚号
 * @retval None
 */
void Key_Scan(KeyHandle_TypeDef* keyHandle)
{	
	/*第二步：按钮对应的引脚端口号和引脚编号*/
    keyHandle->current = HAL_GPIO_ReadPin(keyHandle->GPIO_Port, keyHandle->GPIO_Pin);// 读取当前按键状态

	if(keyHandle->previous == GPIO_PIN_RESET && keyHandle->current == GPIO_PIN_SET)		// 检测到按键从按下状态变为未按下状态，即按键被释放
	{
		if(keyHandle->KeyCallback != NULL)	// 如果回调函数不为空，则调用回调函数
		{
			keyHandle->KeyCallback();	// 调用按键按下时的回调函数
		}	
	}

	keyHandle->previous = keyHandle->current;                                 // 更新前一个按键状态为当前按键状态。

}

