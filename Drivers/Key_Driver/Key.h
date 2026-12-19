#ifndef KEY_H
#define KEY_H
#include "main.h"

/**
  * @brief  Key handle: the struct of one instance, storing its configuration and state.
  *         Managing the GPIO port and pin in a struct makes key configuration more
  *         flexible and extensible.
  */
typedef struct
{   
    /* Configuration */
    GPIO_TypeDef* GPIO_Port;    // GPIO port
    uint16_t GPIO_Pin;          // GPIO pin

    /* Function and action */
    void (*KeyCallback)(void);

    /* State */
    GPIO_PinState previous;
    GPIO_PinState current;
} KeyHandle_TypeDef;



void Key_Init(KeyHandle_TypeDef* keyHandle);

void Key_Scan(KeyHandle_TypeDef* keyHandle);

#endif // KEY_H