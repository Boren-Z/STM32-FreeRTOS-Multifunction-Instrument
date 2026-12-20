#include "dmm.h"
#include "lcd.h"



void DMMLabel_Repaint(void)
{
    
    DMM_Data_t data = DMM_GetData();// Get the DMM data

    // Draw the background
	lcd_set_brush(CARD_BACKGROUND_COLOUR);         
    lcd_set_cursor(117, 215);                       // Start position
	lcd_fill_rect(120, 15);                // Width and height
    // Draw the DMM range
    const char *rangeNames[] = {
        "DMM-50V: ", "DMM-10V: ", "DMM- 2V: ",
        "DMM-1kΩ: ", "DMM-10kΩ: ", "DMM-100kΩ: ", "DMM-1MΩ: "};
	lcd_set_cursor(123, 226);
	lcd_set_pen(0x000000);
	lcd_print_string(rangeNames[data.Range]);

    const char *unitNames[] = { 
        "V", "V", "V", 
        "R", "R", "R", "R"};
    // Draw the DMM reading, printing the float with SI units
    lcd_print_float_si(data.Value, 5, unitNames[data.Range]);
}

