#include <string.h>
#include "Key.h"
#include "buzzer_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "vernier_panel.h"

static KeyHandle_TypeDef key4Handle;

static void Key4Callback(void);


void Key4_Init(void)
{
    key4Handle.GPIO_Pin = KEY4_Pin;
    key4Handle.GPIO_Port = KEY4_GPIO_Port;
    key4Handle.KeyCallback = Key4Callback;
    Key_Init(&key4Handle);
}


void Key4_Scan(void)
{
    Key_Scan(&key4Handle);
}

/**
 * @brief  KEY4 callback, called when KEY4 is released.
 * @param  None
 * @retval None
 */
static void Key4Callback(void)
{
    BuzzerTask_Trigger();
    Run_Type_Panel_Deselect();
    SignalGeneratorPanel_Select();
    Scale_Panel_Deselect();
    Vernier_Panel_Deselect();
}

