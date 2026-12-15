#ifndef KEY_H
#define KEY_H
#include "main.h"

/**
 * @brief  按键句柄，作为一个实例的结构体，用于储存实例的配置和状态信息
 */
typedef struct
{   
    /*实例的配置部分*/
    GPIO_TypeDef* GPIO_Port;    // 按钮对应的GPIO端口
    uint16_t GPIO_Pin;          // 按钮对应的GPIO引脚号

    /*实例的功能与动作*/
    void (*KeyCallback)(void);  // 按钮按下时的回调函数

    /*状态部分*/
    GPIO_PinState previous;     // 前一个时刻按钮的状态
    GPIO_PinState current;      // 当前时刻按钮的状态
} KeyHandle_TypeDef;



void Key_Init(KeyHandle_TypeDef* keyHandle);

void Key_Scan(KeyHandle_TypeDef* keyHandle);

#endif // KEY_H