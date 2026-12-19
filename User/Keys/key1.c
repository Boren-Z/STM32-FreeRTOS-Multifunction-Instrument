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
 * @brief  KEY1 callback, called when KEY1 is released.
 * @param  None
 * @retval None
 */
static void Key1Callback(void)
{

    BuzzerTask_Trigger();
    Run_Type_Panel_Select();
    SignalGeneratorPanel_Deselect();
    Scale_Panel_Deselect();
    Vernier_Panel_Deselect();
}

