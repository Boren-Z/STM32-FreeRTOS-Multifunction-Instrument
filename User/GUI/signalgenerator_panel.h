#ifndef SIGNALGENERATOR_PANEL_H
#define SIGNALGENERATOR_PANEL_H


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



void SignalGeneratorPanel_Repaint(void);

void SignalGeneratorPanel_Select(void);

void SignalGeneratorPanel_Deselect(void);

void SignalGeneratorPanel_Adjust(int Direction);


#endif
