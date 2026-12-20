#include "dmm.h"
#include "lcd.h"


void PWRLabel_Repaint(void)
{


    // Draw the light grey background
	lcd_set_brush(CARD_BACKGROUND_COLOUR);            
    lcd_set_cursor(13, 215);            // Start position
	lcd_fill_rect(90, 15);     // Width and height

    // Write the text
	lcd_set_cursor(20, 227);
	lcd_set_pen(0x000000);
	lcd_print_string("Pwr: ");
    float V_pwr = DMM_GetData().Vpwr;
    lcd_print_float_si(V_pwr, 5, "V");

}