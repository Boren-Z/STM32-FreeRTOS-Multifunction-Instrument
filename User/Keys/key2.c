#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"


static KeyHandle_TypeDef key2Handle;

static void Key2Callback(void);


void Key2_Init(void)
{
    key2Handle.GPIO_Pin = KEY2_Pin;
    key2Handle.GPIO_Port = KEY2_GPIO_Port;
    key2Handle.KeyCallback = Key2Callback;
    Key_Init(&key2Handle);
}


void Key2_Scan(void)
{
    Key_Scan(&key2Handle);
}

/**
 * @brief  KEY2 callback, called when KEY2 is released.
 * @param  None
 * @retval None
 */
static void Key2Callback(void)
{
    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Select();
    Vernier_Panel_Deselect();
}


