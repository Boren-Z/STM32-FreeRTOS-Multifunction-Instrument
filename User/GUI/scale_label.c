#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "scale_panel.h"




void Scale_Label_Repaint(void)
{

    // Draw the background
	lcd_set_brush(CARD_SCALE_BG_COLOUR);
    lcd_set_cursor(191, 6);
	lcd_fill_rect(60, 25); 

    float XScale = Get_X_Scale();

    lcd_set_pen(0x000000);
    lcd_set_cursor(199, 18);
    lcd_print_float_si(XScale, 5, "s");


    float YScale = Get_Y_Scale();


    lcd_set_pen(0x000000);
    lcd_set_cursor(199, 29);
    lcd_print_float_si(YScale, 5, "V");

}

