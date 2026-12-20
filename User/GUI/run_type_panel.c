#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"

typedef enum
{
    CURSOR_NONE = -1,
    CURSOR_ON = 0,
} Cursor_RT_Pos_t;// Enum: whether the cursor is selected

typedef enum
{
    TYPE_AUTO = 0,
    TYPE_STEP,
    TYPE_COUNT
} RunType_t;// Enum: run modes

static const char *const Type_Name[TYPE_COUNT] = {
    [TYPE_AUTO] = "AUTO",
    [TYPE_STEP] = "STEP",
};// Name table with fixed values and addresses

static Cursor_RT_Pos_t CursorPos = CURSOR_NONE;

static RunType_t RunType = TYPE_AUTO;

extern EventGroupHandle_t xEventGroupForLCD;

void Run_Type_Panel_Repaint(void)
{
    // 1* Draw the background
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 8);       // Title background position
    lcd_fill_rect(60, 15);  // Fill with colour

    // 2* Draw the title text
    lcd_set_pen(0x000000);          // Pen colour
    lcd_set_cursor(262, 21);       // Text position
    lcd_print_string("RUN TYPE");

    // 3* Draw the value panel background
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 23);
    lcd_fill_rect(60, 35);


    // 4* Draw the first parameter
    // Cursor
    if(CursorPos == CURSOR_ON)
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(260, 34);
        lcd_fill_rect(60, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    
    // Parameter
    lcd_set_cursor(275, 43);
    lcd_set_pen(0x000000);

    lcd_print_string(Type_Name[RunType]);
}

/**
 * @brief  Run type panel selection
 * @param  None
 * @retval None
 */
void Run_Type_Panel_Select(void)
{
    CursorPos = CURSOR_ON;//Turn the state to ON

    RunType = (RunType + 1) % 2;

    xEventGroupSetBits(xEventGroupForLCD, RUNTYPE_PANEL_RAPAINT_BIT);
}


/**
 * @brief  Run type panel deselection
 * @param  None
 * @retval None
 */
void Run_Type_Panel_Deselect(void)
{

    if (CursorPos < CURSOR_ON) return;// Already NONE, nothing to do

    CursorPos = CURSOR_NONE;

    xEventGroupSetBits(xEventGroupForLCD, RUNTYPE_PANEL_RAPAINT_BIT);
}

