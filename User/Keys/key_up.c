#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef keyUPHandle;

static void Key_UP_Callback(void);


/**
 * @brief  Initialize the UP key.
 * @note   Stores the GPIO port, pin and callback of the UP key in keyUPHandle.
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
 * @brief  UP key callback, called when the UP key is released.
 * @param  None
 * @retval None
 */
static void Key_UP_Callback(void)
{
    BuzzerTask_Trigger();
    SignalGeneratorPanel_Adjust(1);
    Scale_Panel_Adjust(1);
    Vernier_Panel_Adjust(1);
}



