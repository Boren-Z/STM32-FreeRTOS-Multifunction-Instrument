#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd.h"
#include "lcd_task.h"
#include <stddef.h>
#include <sys/_intsup.h>
#include "signalgenerator_panel.h"
#include "waveform_generator.h"


typedef enum
{
    CURSOR_NONE = -1,   // 无选中
    CURSOR_SHAPE = 0,   // 波形参数
    CURSOR_FREQ = 1,    // 频率参数
    CURSOR_COUNT        // 参数个数
} Cursor_SG_Pos_t;

typedef enum
{
    SHAPE_OFF = 0,
    SHAPE_SIN,
    SHAPE_TRI,
    SHAPE_SQR,
    SHAPE_COUNT         
} SG_Shape_t;

static Cursor_SG_Pos_t position = CURSOR_NONE;     // 光标位置

static SG_Shape_t shape = SHAPE_SIN;

static float freq = 1.0e3f; //频率

extern EventGroupHandle_t xEventGroupForLCD;

static const char *const shapeName[SHAPE_COUNT] = {
    [SHAPE_OFF] = "OFF",
    [SHAPE_SIN] = "SIN",
    [SHAPE_TRI] = "TRI",
    [SHAPE_SQR] = "SQR",
};


void SignalGeneratorPanel_Repaint(void)
{
    // 1* 绘制洋红色背景
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 185);       // 标题背景坐标
    lcd_fill_rect(60, 15);  //颜色填充

    // 2* 绘制标题文字
    lcd_set_pen(0x000000);          //画笔颜色
    lcd_set_cursor(270, 198);       //字迹坐标
    lcd_print_string("SIGNAL");

    // 3* 绘制数字面板背景
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 200);
    lcd_fill_rect(60, 35);

    // 4* 绘制第一个参数
    if (position == CURSOR_SHAPE) //光标绘制
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(262, 206);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    // 参数具体值
    lcd_set_cursor(280, 216);
    lcd_set_pen(0x000000);
    lcd_print_string(shapeName[shape]);



    // 5* 绘制第二个参数
    if (position == CURSOR_FREQ) 
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(262, 219);
        lcd_fill_rect(58, 10);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    lcd_set_cursor(263, 229);
    lcd_set_pen(0x000000);
    lcd_print_float_si(freq, 6, "Hz");
}


void SignalGeneratorPanel_Select(void)
{
    if (position < CURSOR_SHAPE) //如果没有被选中
    {
        position = CURSOR_SHAPE; //选中
    }
    else 
    {   // 通过取余数实现在CURSOR_SHAPE和CURSOR_FREQ切换 

        position = ((position + 1) % CURSOR_COUNT);
    }


    // 由于信号发生器面板变化，时间组发生相应改变
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);

}


void SignalGeneratorPanel_Deselect(void)
{
    if (position < CURSOR_SHAPE) return;        //如果没有被选中
    

    position = CURSOR_NONE;

    // 由于信号发生器面板变化，时间组发生相应改变
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);
    
}

void SignalGeneratorPanel_Adjust(int Direction)
{
    if (position < CURSOR_SHAPE) return;        //没到波形界面则不执行

    if (position == CURSOR_SHAPE)               //选中波形项
    {
        shape = (shape - Direction + 4) %4;

        Waveform_Generator_Reload(shape, freq);
    }

    else if (position == CURSOR_FREQ)           //选中频率项
    {
        const float FrequencyList[] = { 50,  100, 200,  500,1000,
                                        2000,5000,10000,50000};

        size_t len = sizeof(FrequencyList) / sizeof(float); //数组长度

        int i;

        for (i = 0; i < len; i++) //定位当前频率点，默认频率值是freq，扫描搜索freq位置
        {
            if (FrequencyList[i] == freq)
            {
                break; //搜索到默认点，结束循环
            }
        }

        i = (i + Direction + (int)len) % (int)len; //实现循环切换
        freq = FrequencyList[i];                   //设置频率值为下一个频率点


        Waveform_Generator_Reload(shape, freq);

    }
    // 由于信号发生器面板变化，时间组发生相应改变
    xEventGroupSetBits(xEventGroupForLCD, SIGGEN_PANEL_RAPAINT_BIT);

}