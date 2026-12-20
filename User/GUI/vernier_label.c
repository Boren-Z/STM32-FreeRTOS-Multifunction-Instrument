#include "lcd.h"
#include "scale_panel.h"
#include "vernier_panel.h"
#include "vernier_label.h"


void Vernier_Label_Repaint(void)
{
    // 1* Draw the off-white background
    lcd_set_brush(0xfbffff);
    lcd_set_cursor(13, 6);       // Background position
    lcd_fill_rect(169, 13);  // Fill with colour

    // 2* Draw the blue background
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(13, 21);       // Background position
    lcd_fill_rect(169, 13);  // Fill with colour

    // 3* Draw the white background
    lcd_set_brush(0xffffff);
    lcd_set_cursor(13, 36);       // Background position
    lcd_fill_rect(169, 13);  // Fill with colour



    // Calculate the vernier values
    float X1 = Get_X_Scale() * HORIZONTAL_GRID_NUM * Get_X1_Vernier() / 100.0f;
    float X2 = Get_X_Scale() * HORIZONTAL_GRID_NUM * Get_X2_Vernier() / 100.0f;

    float Y1 = Get_Y_Scale() * VERTICAL_GRID_NUM * Get_Y1_Vernier() / 100.0f;
    float Y2 = Get_Y_Scale() * VERTICAL_GRID_NUM * Get_Y2_Vernier() / 100.0f;

    // 4* Draw the X1 value
    lcd_set_brush(0xffffff);
    lcd_set_cursor(23, 16);
    lcd_print_string("X1:");
    lcd_print_float_si(X1, 5, "s");


    // 5* Draw the X2 value
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(23, 31);
    lcd_print_string("X2:");
    lcd_print_float_si(X2, 5, "s");



    // 6* Draw the Y1 value
    lcd_set_brush(0xffffff);
    lcd_set_cursor(110, 16);
    lcd_print_string("Y1:");
    lcd_print_float_si(Y1, 5, "V");
    // 7* Draw the Y2 value
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(110, 31);
    lcd_print_string("Y2:");
    lcd_print_float_si(Y2, 5, "V");


    // 8* Draw the delta X value
    lcd_set_brush(0xffffff);
    lcd_set_cursor(23, 46);
    lcd_print_string("dX:");
    lcd_print_float_si(X2-X1, 5, "s");
    // 9* Draw the delta Y value
    lcd_set_brush(0xffffff);
    lcd_set_cursor(111, 46);
    lcd_print_string("dY:");
    lcd_print_float_si(Y2-Y1, 5, "V");


}

