#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "stdio.h"
#include <stdint.h>
#include "waveform_capture.h"

extern EventGroupHandle_t xEventGroupForLCD;

typedef enum
{
    CURSOR_NONE = -1,
    CURSOR_X = 0,
    CURSOR_Y = 1
} Scale_Curosr_Pos_t;//有无光标情况下

// typedef enum
// {
//     NAME_X,
//     NAME_Y,
//     NAME_COUNT
// } AxisName_t;//有无光标情况下

static Scale_Curosr_Pos_t position = CURSOR_NONE;
//缩放信息列表(time)
static const float XScaleList[] = { 10.0e-6f,   20.0e-6f,   50.0e-6f,
                                    100.0e-6f,  200.0e-6f,  500.0e-6f,
                                    1.0e-3f,    2.0e-3f,    5.0e-3f,
                                    10.0e-3f,   20.0e-3f,  50.0e-3f,
                                    100.0e-3f, 200.0e-3f, 500.0e-3f};
//列表长
static const int XScaleListLen = sizeof(XScaleList)/ sizeof(float);
//档位在列表中位置
static int XScaleIndex = 5;

//缩放信息列表(Voltage)
static const float YScaleList[] = { 1.0e-3f,    2.0e-3f,    5.0e-3f, 
                                    10.0e-3f,   20.0e-3f,   50.0e-3f, 
                                    100.0e-3f,  200.0e-3f,  500.0e-3f, 
                                    1.0f,};
//列表长
static const int YScaleListLen = sizeof(YScaleList)/ sizeof(float);
//档位在列表中位置
static int YScaleIndex = 9;

void Scale_Panel_Repaint(void)
{
    // 1* 绘制洋红色背景
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 67);       // 标题背景坐标
    lcd_fill_rect(60, 35);  //颜色填充

    // 2* 绘制标题文字
    lcd_set_pen(0x000000);          //画笔颜色
    lcd_set_cursor(275, 80);       //字迹坐标
    lcd_print_string("SCALE");

    // 3* 绘制数字面板背景
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 82);
    lcd_fill_rect(60, 35);

    // 4* 绘制第一个参数
    if (position == CURSOR_X) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(275, 94);
        lcd_fill_rect(9, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // 参数具体值
    lcd_set_cursor(275, 103);
    lcd_set_pen(0x000000);
    lcd_print_string("X");

    // 4* 绘制第二个参数
    if (position == CURSOR_Y) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(294, 94);
        lcd_fill_rect(9, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // 参数具体值
    lcd_set_cursor(295, 103);
    lcd_set_pen(0x000000);
    lcd_print_string("Y");


}


void Scale_Panel_Select(void)
{
    if (position < CURSOR_X) 
    {
        position = CURSOR_X;
    }
    else 
    {
        position = (position+1) % 2;
    }

    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT);
}

void Scale_Panel_Deselect(void)
{
    if (position < CURSOR_X) return;

    position = CURSOR_NONE;

    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT);

}


void Scale_Panel_Adjust(int Direction)
{
    if (position < CURSOR_X) return;

    if (position == CURSOR_X) //第一个参数选中
    {
        XScaleIndex = XScaleIndex + Direction;//索引案件切换
        if (XScaleIndex < 0) XScaleIndex = 0;
        if (XScaleIndex >= XScaleListLen) XScaleIndex = XScaleListLen-1;


        //最优采样率计算
        uint32_t Best_Sampling_Rate;
        Best_Sampling_Rate = 1024.0f / (XScaleList[XScaleIndex]* 8);

        Waveform_Capture_SetSamplingRate(Best_Sampling_Rate);
    }

    else //第二个
    {
        YScaleIndex = YScaleIndex + Direction;//索引案件切换
        if (YScaleIndex < 0) YScaleIndex = 0;
        if (YScaleIndex >= YScaleListLen) YScaleIndex = YScaleListLen-1;

    }

    // 调整档位时同时也对标签置位，调用 Scale_Label_Repaint() 数值刷新
    xEventGroupSetBits(xEventGroupForLCD, SCALE_PANEL_RAPAINT_BIT | SCALE_LABEL_RAPAINT_BIT);


}


float Get_X_Scale(void)
{
    return XScaleList[XScaleIndex];
}


float Get_Y_Scale(void)
{
    return YScaleList[YScaleIndex];
}
