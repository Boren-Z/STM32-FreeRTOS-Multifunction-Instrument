#include "dmm.h"
#include "lcd.h"


void PWRLabel_Repaint(void)
{


    // 绘制浅灰色背景
	lcd_set_brush(CARD_BACKGROUND_COLOUR);            //浅灰
    lcd_set_cursor(13, 215);            //启始坐标
	lcd_fill_rect(90, 15);     //宽高参数

    // 写入文字
	lcd_set_cursor(20, 227);
	lcd_set_pen(0x000000);
	lcd_print_string("Pwr: ");
    float V_pwr = DMM_GetData().Vpwr;
    lcd_print_float_si(V_pwr, 5, "V");

}