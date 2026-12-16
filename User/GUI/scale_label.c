#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "scale_panel.h"




void Scale_Label_Repaint(void)
{

    // 绘制背景
	lcd_set_brush(0xdaa400);
    lcd_set_cursor(187, 6);
	lcd_fill_rect(60, 25); 

    float XScale = Get_X_Scale();

    lcd_set_pen(0x000000);
    lcd_set_cursor(195, 18);
    lcd_print_float_si(XScale, 5, "s");


    float YScale = Get_Y_Scale();


    lcd_set_pen(0x000000);
    lcd_set_cursor(195, 29);
    lcd_print_float_si(YScale, 5, "V");

}

