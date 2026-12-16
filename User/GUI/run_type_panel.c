#include "lcd.h"
#include "FreeRTOS.h"
#include "event_groups.h"
#include "lcd_task.h"

typedef enum
{
    CURSOR_NONE = -1,
    CURSOR_ON = 0,
} Cursor_RT_Pos_t;

typedef enum
{
    TYPE_AUTO = 0,
    TYPE_STEP,
    TYPE_COUNT
} RunType_t;

static const char *const Type_Name[TYPE_COUNT] = {
    [TYPE_AUTO] = "AUTO",
    [TYPE_STEP] = "STEP",
};

static Cursor_RT_Pos_t CursorPos = CURSOR_NONE;

static RunType_t RunType = TYPE_AUTO;

extern EventGroupHandle_t xEventGroupForLCD;

void Run_Type_Panel_Repaint(void)
{
    // 1* 绘制洋红色背景
    lcd_set_brush(CARD_LABEL_COLOUR);
    lcd_set_cursor(260, 8);       // 标题背景坐标
    lcd_fill_rect(60, 15);  //颜色填充

    // 2* 绘制标题文字
    lcd_set_pen(0x000000);          //画笔颜色
    lcd_set_cursor(262, 21);       //字迹坐标
    lcd_print_string("RUN TYPE");

    // 3* 绘制数字面板背景
    lcd_set_brush(CARD_BACKGROUND_COLOUR);
    lcd_set_cursor(260, 23);
    lcd_fill_rect(60, 35);


    // 4* 绘制第一个参数
    //光标
    if(CursorPos == CURSOR_ON)
    {
        lcd_set_brush(CARD_CURSOR_COLOUR);
        lcd_set_cursor(260, 34);
        lcd_fill_rect(60, 11);
    }
    else 
    {
        lcd_set_brush(CARD_BACKGROUND_COLOUR);
    }
    
    //参数
    lcd_set_cursor(275, 43);
    lcd_set_pen(0x000000);

    lcd_print_string(Type_Name[RunType]);
}

void Run_Type_Panel_Select(void)
{
    CursorPos = CURSOR_ON;

    RunType = (RunType + 1) % 2;

    xEventGroupSetBits(xEventGroupForLCD, RUNTYPE_PANEL_RAPAINT_BIT);
}


void Run_Type_Panel_Deselect(void)
{

    if (CursorPos < CURSOR_ON) return;

    CursorPos = CURSOR_NONE;

    xEventGroupSetBits(xEventGroupForLCD, RUNTYPE_PANEL_RAPAINT_BIT);
}

