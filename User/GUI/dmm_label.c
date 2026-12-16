#include "dmm.h"
#include "lcd.h"



void DMMLabel_Repaint(void)
{
    // 获取DMM数据
    DMM_Data_t data = DMM_GetData();

    // 绘制浅灰色背景
	lcd_set_brush(CARD_BACKGROUND_COLOUR);            //浅灰
    lcd_set_cursor(117, 215);            //启始坐标
	lcd_fill_rect(120, 15);     //宽高参数
    // 绘制数字万用表挡位
    const char *rangeNames[] = {
        "DMM-50V: ", "DMM-10V: ", "DMM- 2V: ",
        "DMM-1kΩ: ", "DMM-10kΩ: ", "DMM-100kΩ: ", "DMM-1MΩ: "};
	lcd_set_cursor(123, 226);
	lcd_set_pen(0x000000);
	lcd_print_string(rangeNames[data.Range]);

    const char *unitNames[] = { 
        "V", "V", "V", 
        "R", "R", "R", "R"};
    // 绘制万用表具体数值，国际单位制打印浮点数
    lcd_print_float_si(data.Value, 5, unitNames[data.Range]);
}

