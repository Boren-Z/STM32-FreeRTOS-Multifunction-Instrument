#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "stdio.h"
#include <stdint.h>
#include "waveform_capture.h"

extern EventGroupHandle_t xEventGroupForLCD;

typedef enum
{
    CURSOR_NONE = -1,
    CURSOR_X = 0,
    CURSOR_Y = 1
} Scale_Curosr_Pos_t;// Cursor states, with or without a cursor

static Scale_Curosr_Pos_t position = CURSOR_NONE;
static const float XScaleList[] = { 10.0e-6f,   20.0e-6f,   50.0e-6f,
                                    100.0e-6f,  200.0e-6f,  500.0e-6f,
                                    1.0e-3f,    2.0e-3f,    5.0e-3f,
                                    10.0e-3f,   20.0e-3f,  50.0e-3f,
                                    100.0e-3f, 200.0e-3f, 500.0e-3f};   // Scale list (time)

static const int XScaleListLen = sizeof(XScaleList)/ sizeof(float);                     // List length

static int XScaleIndex = 5;                                                             // Position of the scale in the list

static const float YScaleList[] = { 1.0e-3f,    2.0e-3f,    5.0e-3f, 
                                    10.0e-3f,   20.0e-3f,   50.0e-3f, 
                                    100.0e-3f,  200.0e-3f,  500.0e-3f, 
                                    1.0f,};                                         // Scale list (voltage)
static const int YScaleListLen = sizeof(YScaleList)/ sizeof(float);
static int YScaleIndex = 9;                                                             // Position of the scale in the list


void Scale_Panel_Repaint(void)
{
    // 1* Draw the background
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 67);       // Title background position
    lcd_fill_rect(60, 35);  // Fill with colour

    // 2* Draw the title text
    lcd_set_pen(0x000000);          // Pen colour
    lcd_set_cursor(275, 80);       // Text position
    lcd_print_string("SCALE");

    // 3* Draw the value panel background
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 82);
    lcd_fill_rect(60, 35);

    // 4* Draw the first parameter
    if (position == CURSOR_X) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(275, 94);
        lcd_fill_rect(9, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // Parameter value
    lcd_set_cursor(275, 103);
    lcd_set_pen(0x000000);
    lcd_print_string("X");

    // 5* Draw the second parameter
    if (position == CURSOR_Y) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(294, 94);
        lcd_fill_rect(9, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // Parameter value
    lcd_set_cursor(295, 103);
    lcd_set_pen(0x000000);
    lcd_print_string("Y");


}


void Scale_Panel_Select(void)
{
    if (position < CURSOR_X) 
    {
        position = CURSOR_X;
    }
    else 
    {
        position = (position+1) % 2;                        // Cycle through the selection
    }

    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT);
}

void Scale_Panel_Deselect(void)
{
    if (position < CURSOR_X) return;

    position = CURSOR_NONE;

    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT);

}

/**
 * @brief  Adjust the selected scale with the UP/DOWN keys
 * @param  int Direction
 * @retval None
 */
void Scale_Panel_Adjust(int Direction)
{
    if (position < CURSOR_X) return;

    if (position == CURSOR_X) // First parameter selected
    {
        XScaleIndex = XScaleIndex + Direction;// Change the index with the keys
        if (XScaleIndex < 0) XScaleIndex = 0;
        if (XScaleIndex >= XScaleListLen) XScaleIndex = XScaleListLen-1;


        // Calculate the optimal sampling rate
        uint32_t Best_Sampling_Rate;
        Best_Sampling_Rate = 1024.0f / (XScaleList[XScaleIndex]* 8);

        Waveform_Capture_SetSamplingRate(Best_Sampling_Rate);
    }

    else // Second parameter
    {
        YScaleIndex = YScaleIndex + Direction;// Change the index with the keys
        if (YScaleIndex < 0) YScaleIndex = 0;
        if (YScaleIndex >= YScaleListLen) YScaleIndex = YScaleListLen-1;

    }

    // When the scale changes, also set the label bit so that Scale_Label_Repaint() refreshes the value
    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT | SCALE_LABEL_RAPAINT_BIT);


}


float Get_X_Scale(void)
{
    return XScaleList[XScaleIndex];
}


float Get_Y_Scale(void)
{
    return YScaleList[YScaleIndex];
}
