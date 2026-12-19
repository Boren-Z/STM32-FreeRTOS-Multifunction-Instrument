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
 * @brief  KEY3 callback, called when KEY3 is released.
 * @param  None
 * @retval None
 */
static void Key3Callback(void)
{
    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Deselect();
    Vernier_Panel_Select();
}

