#include "lcd.h"
#include "scale_panel.h"
#include "vernier_panel.h"
#include "vernier_label.h"


void Vernier_Label_Repaint(void)
{
    //1* 绘制天蓝背景
    lcd_set_brush(0xfbffff);
    lcd_set_cursor(13, 6);       // 标题背景坐标
    lcd_fill_rect(169, 13);  //颜色填充

    //2* 绘制红色背景
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(13, 21);       // 标题背景坐标
    lcd_fill_rect(169, 13);  //颜色填充

    //3* 绘制纯白背景
    lcd_set_brush(0xffffff);
    lcd_set_cursor(13, 36);       // 标题背景坐标
    lcd_fill_rect(169, 13);  //颜色填充



    //运算游标数值
    float X1 = Get_X_Scale() * HORIZONTAL_GRID_NUM * Get_X1_Vernier() / 100.0f;
    float X2 = Get_X_Scale() * HORIZONTAL_GRID_NUM * Get_X2_Vernier() / 100.0f;

    float Y1 = Get_Y_Scale() * VERTICAL_GRID_NUM * Get_Y1_Vernier() / 100.0f;
    float Y2 = Get_Y_Scale() * VERTICAL_GRID_NUM * Get_Y2_Vernier() / 100.0f;

    //4* 绘制X1数值
    lcd_set_brush(0xffffff);
    lcd_set_cursor(23, 16);
    lcd_print_string("X1:");
    lcd_print_float_si(X1, 5, "s");


    //4* 绘制X2数值
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(23, 31);
    lcd_print_string("X2:");
    lcd_print_float_si(X2, 5, "s");



    //4* 绘制Y1数值
    lcd_set_brush(0xffffff);
    lcd_set_cursor(110, 16);
    lcd_print_string("Y1:");
    lcd_print_float_si(Y1, 5, "V");
    //4* 绘制Y2数值
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(110, 31);
    lcd_print_string("Y2:");
    lcd_print_float_si(Y2, 5, "V");


    //4* 绘制deltax数值
    lcd_set_brush(0xffffff);
    lcd_set_cursor(23, 46);
    lcd_print_string("dX:");
    lcd_print_float_si(X2-X1, 5, "s");
    //4* 绘制deltaY数值
    lcd_set_brush(0xffffff);
    lcd_set_cursor(111, 46);
    lcd_print_string("dY:");
    lcd_print_float_si(Y2-Y1, 5, "V");


}

