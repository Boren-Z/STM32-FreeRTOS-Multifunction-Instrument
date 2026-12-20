#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"


extern EventGroupHandle_t xEventGroupForLCD;

typedef enum
{
    CURSOR_NONE = -1,
    CURSOR_X1 = 0,
    CURSOR_X2,

    CURSOR_Y1,
    CURSOR_Y2
} Vernier_Curosr_Pos_t; // Cursor states, with or without a cursor


static Vernier_Curosr_Pos_t cursor_position = CURSOR_NONE;

static int vernier_X1_position = 25;    // Initial X vernier position (non-negative)
static int vernier_X2_position = 75;

static int vernier_Y1_position = -50;   // Initial Y vernier position (signed)
static int vernier_Y2_position = 50;


void Vernier_Panel_Repaint(void)
{
    // 1* Draw the background
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 126);       // Title background position
    lcd_fill_rect(60, 15);  // Fill with colour

    // 2* Draw the title text
    lcd_set_pen(0x000000);          // Pen colour
    lcd_set_cursor(265, 139);       // Text position
    lcd_print_string("VERNIER");

    // 3* Draw the value panel background
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 141);
    lcd_fill_rect(60, 35);

    // 4* Draw the first parameter
    if (cursor_position == CURSOR_X1) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(271, 148);
        lcd_fill_rect(16, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }

    // Parameter value
    lcd_set_cursor(272, 158);
    lcd_set_pen(0x000000);
    lcd_print_string("X1");

    // 5* Draw the second parameter
    if (cursor_position == CURSOR_X2) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(292, 148);
        lcd_fill_rect(16, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }

    // Parameter value
    lcd_set_cursor(293, 158);
    lcd_set_pen(0x000000);
    lcd_print_string("X2");

    // 6* Draw the third parameter
    if (cursor_position == CURSOR_Y1) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(271, 161);
        lcd_fill_rect(16, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // Parameter value
    lcd_set_cursor(272, 171);
    lcd_set_pen(0x000000);
    lcd_print_string("Y1");

    // 7* Draw the fourth parameter
    if (cursor_position == CURSOR_Y2) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(292, 161);
        lcd_fill_rect(16, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // Parameter value
    lcd_set_cursor(293, 171);
    lcd_set_pen(0x000000);
    lcd_print_string("Y2");
}

void Vernier_Panel_Select(void)
{
    if (cursor_position < CURSOR_X1) 
    {
        cursor_position = CURSOR_X1;
    }
    else 
    {
        cursor_position = (cursor_position+1) % 4;
    }

    xEventGroupSetBits(xEventGroupForLCD, VERNIER_PANEL_RAPAINT_BIT);
}


void Vernier_Panel_Deselect(void)
{
    if (cursor_position < CURSOR_X1) return;

    cursor_position = CURSOR_NONE;

    xEventGroupSetBits(xEventGroupForLCD, VERNIER_PANEL_RAPAINT_BIT);

}

void Vernier_Panel_Adjust(int Direction)
{
    if (cursor_position < CURSOR_X1) return;

    if (cursor_position == CURSOR_X1) 
    {
        vernier_X1_position += Direction;
        if (vernier_X1_position < 0) vernier_X1_position=0;
        if (vernier_X1_position > 100) vernier_X1_position=100;// Clamp
    }
    else if (cursor_position == CURSOR_X2) 
    {
        vernier_X2_position += Direction;
        if (vernier_X2_position < 0) vernier_X2_position=0;
        if (vernier_X2_position > 100) vernier_X2_position=100;
    }
    else if (cursor_position == CURSOR_Y1) 
    {
        vernier_Y1_position += Direction;
        if (vernier_Y1_position < -100) vernier_Y1_position=-100;
        if (vernier_Y1_position > 100) vernier_Y1_position=100;
    }
    else if (cursor_position == CURSOR_Y2) 
    {
        vernier_Y2_position += Direction;
        if (vernier_Y2_position < -100) vernier_Y2_position=-100;
        if (vernier_Y2_position > 100) vernier_Y2_position=100;
    }

    xEventGroupSetBits(xEventGroupForLCD, VERNIER_PANEL_RAPAINT_BIT | WAVEFORM_PANEL_RAPAINT_BIT | VERNIER_LABEL_RAPAINT_BIT);
}

int Get_X1_Vernier(void)
{
    return vernier_X1_position;
}
int Get_X2_Vernier(void)
{
    return vernier_X2_position;
}
int Get_Y1_Vernier(void)
{
    return vernier_Y1_position;
}
int Get_Y2_Vernier(void)
{
    return vernier_Y2_position;
}
