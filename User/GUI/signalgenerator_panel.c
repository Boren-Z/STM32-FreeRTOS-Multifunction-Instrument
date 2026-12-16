#include "lcd.h"
#include <assert.h>
#include <sys/_intsup.h>


static int cursorPos = 0; //<0-NULL; 0-第一个参数； 1-第二个 

static int shape = 1; //0-OFF; 1-sinwave; 2-triangle; 3-square

static float freq = 1.0e3f; //频率

void SignalGeneratorPanel_Repaint(void)
{
    // 1* 绘制洋红色背景
    lcd_set_brush(0xff7bff);
    lcd_set_cursor(260, 184);       // 标题背景坐标
    lcd_fill_rect(60, 15);  //颜色填充

    // 2* 绘制标题文字
    lcd_set_pen(0x000000);          //画笔颜色
    lcd_set_cursor(260, 197);       //字迹坐标
    lcd_print_string("gen");

    // 3* 绘制数字面板背景
    lcd_set_brush(0xcccccc);
    lcd_set_cursor(260, 199);
    lcd_fill_rect(60, 35);

    // 4* 绘制第一个参数
    if (cursorPos == 0) 
    {
        lcd_set_brush(0x00ffff);
        lcd_set_cursor(262, 202);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(0xcccccc);
    }
    // 参数具体值
    lcd_set_cursor(262, 212);
    lcd_set_pen(0x000000);
    if (shape ==0) lcd_print_string("OFF");
    else if (shape == 1)  lcd_print_string("SIN");
    else if (shape == 2)  lcd_print_string("TRI");
    else  lcd_print_string("SQR");

    // 5* 绘制第二个参数

    if (cursorPos == 1) 
    {
        lcd_set_brush(0x00ffff);
        lcd_set_cursor(262, 212);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(0xcccccc);
    }

    lcd_set_cursor(263, 222);
    lcd_set_pen(0x000000);
    lcd_print_float_si(freq, 6, "Hz");
}