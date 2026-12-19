#include <string.h>
#include "buzzer_task.h"
#include "Key.h"
#include "signalgenerator_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef keyDOWNHandle; // Instantiated by creating a handle

static void Key_DOWN_Callback(void);

/**
 * @brief  Initialize the DOWN key.
 * @note   Stores the GPIO port, pin and callback of the DOWN key in keyDOWNHandle.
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

void Key_Down_Scan(void)
{
    Key_Scan(&keyDOWNHandle);
}

/**
 * @brief  DOWN key callback, called when the DOWN key is released.
 * @param  None
 * @retval None
 */
static void Key_DOWN_Callback(void)
{
    BuzzerTask_Trigger();
    SignalGeneratorPanel_Adjust(-1);
    Scale_Panel_Adjust(-1);
    Vernier_Panel_Adjust(-1);

}


