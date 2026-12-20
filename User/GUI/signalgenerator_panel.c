#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd.h"
#include "lcd_task.h"
#include <stddef.h>
#include <sys/_intsup.h>
#include "signalgenerator_panel.h"
#include "waveform_generator.h"


typedef enum
{
    CURSOR_NONE = -1,   // Nothing selected
    CURSOR_SHAPE = 0,   // Waveform parameter
    CURSOR_FREQ = 1,    // Frequency parameter
    CURSOR_COUNT        // Number of parameters
} Cursor_SG_Pos_t;

typedef enum
{
    SHAPE_OFF = 0,
    SHAPE_SIN,
    SHAPE_TRI,
    SHAPE_SQR,
    SHAPE_COUNT         
} SG_Shape_t;

static Cursor_SG_Pos_t position = CURSOR_NONE;     // Cursor position

static SG_Shape_t shape = SHAPE_SIN;

static float freq = 1.0e3f; // Frequency

extern EventGroupHandle_t xEventGroupForLCD;

static const char *const shapeName[SHAPE_COUNT] = {
    [SHAPE_OFF] = "OFF",
    [SHAPE_SIN] = "SIN",
    [SHAPE_TRI] = "TRI",
    [SHAPE_SQR] = "SQR",
};


void SignalGeneratorPanel_Repaint(void)
{
    // 1* Draw the background
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 185);       // Title background position
    lcd_fill_rect(60, 15);  // Fill with colour

    // 2* Draw the title text
    lcd_set_pen(0x000000);          // Pen colour
    lcd_set_cursor(270, 198);       // Text position
    lcd_print_string("SIGNAL");

    // 3* Draw the value panel background
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 200);
    lcd_fill_rect(60, 35);

    // 4* Draw the first parameter
    if (position == CURSOR_SHAPE) // Draw the cursor
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(262, 206);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // Parameter value
    lcd_set_cursor(280, 216);
    lcd_set_pen(0x000000);
    lcd_print_string(shapeName[shape]);



    // 5* Draw the second parameter
    if (position == CURSOR_FREQ) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(262, 219);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    lcd_set_cursor(263, 229);
    lcd_set_pen(0x000000);
    lcd_print_float_si(freq, 6, "Hz");
}


void SignalGeneratorPanel_Select(void)
{
    if (position < CURSOR_SHAPE) // If not selected
    {
        position = CURSOR_SHAPE; // Select it
    }
    else 
    {   // Switch between CURSOR_SHAPE and CURSOR_FREQ using the remainder

        position = ((position + 1) % CURSOR_COUNT);
    }
    // The signal generator panel changed, so set its bit in the event group
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);

}


void SignalGeneratorPanel_Deselect(void)
{
    if (position < CURSOR_SHAPE) return;        // If not selected
    

    position = CURSOR_NONE;

    // The signal generator panel changed, so set its bit in the event group
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);
    
}

void SignalGeneratorPanel_Adjust(int Direction)
{
    if (position < CURSOR_SHAPE) return;        // Do nothing if not selected

    if (position == CURSOR_SHAPE)               // Waveform selected
    {
        shape = (shape - Direction + 4) %4;

        Waveform_Generator_Reload(shape, freq);
    }

    else if (position == CURSOR_FREQ)           // Frequency selected
    {
        const float FrequencyList[] = { 50,  100, 200,  500,1000,
                                        2000,5000,10000,50000};

        size_t len = sizeof(FrequencyList) / sizeof(float); // Array length

        int i;

        for (i = 0; i < len; i++) // Scan the list to find the position of the current frequency freq
        {
            if (FrequencyList[i] == freq)
            {
                break; // Found the current frequency, end the loop
            }
        }

        i = (i + Direction + (int)len) % (int)len; // Wrap around the list
        freq = FrequencyList[i];                   // Set the frequency to the newly selected point


        Waveform_Generator_Reload(shape, freq);

    }
    // The signal generator panel changed, so set its bit in the event group
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);

}