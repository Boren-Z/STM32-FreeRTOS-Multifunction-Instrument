#include "main.h"
#include <math.h>
#include <string.h>
#include "dmm.h"
#include "stm32f1xx_hal_dac.h"

#define PI  3.141592653589793238462643383279

static uint16_t waveform[1000];//每周期存储1000点
extern TIM_HandleTypeDef htim5;
extern DAC_HandleTypeDef hdac;

static void Waveform_Generator_SetDACSamplingRate(uint32_t SamplingRate);
static void Waveform_Generator_Info_Prepare(int Shape, uint32_t NumofPoints);


void Waveform_Generator_Reload(int Shape, float Freq)
{
    // 0 reload波形之前先关闭DAC模块
    HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);


    // 1. 计算采样率与单个周期采样点数
    uint32_t SamplingRate, NumofPoints = 1000;

    SamplingRate = Freq * 1000;

    if (SamplingRate > 500e3) 
    {
        SamplingRate = 500e3;
        NumofPoints = SamplingRate / Freq;
    }
    // 2. 将采样率设置到硬件
    Waveform_Generator_SetDACSamplingRate(SamplingRate);

    // 3. 准备波形数据
    Waveform_Generator_Info_Prepare(Shape, NumofPoints);


    // 4.完成填充之后打开
    HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t *)waveform, NumofPoints, DAC_ALIGN_12B_R);
}

//与波形捕捉采样率一样
static void Waveform_Generator_SetDACSamplingRate(uint32_t SamplingRate)
{
    if (SamplingRate > 500e3) SamplingRate = 500e3;

    uint32_t PSC = 0;
    uint32_t ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;//强制类型转换

    while (ARR > (pow(2, 16) - 1)) //定时器最大ARR不能超过16位的这个数值
    {
        PSC ++;
        ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;
    }

    HAL_TIM_Base_Stop(&htim5);

    __HAL_TIM_SET_PRESCALER(&htim5, PSC);
    __HAL_TIM_SET_AUTORELOAD(&htim5, ARR);

    __HAL_TIM_SET_COUNTER(&htim5, 0);
    htim5.Instance->EGR = TIM_EGR_UG;   // 立刻生成更新事件，让 PSC 马上生效

    HAL_TIM_Base_Start(&htim5);

}

static void Waveform_Generator_Info_Prepare(int Shape, uint32_t NumofPoints)
{
    float Vdda =  DMM_GetData().Vdda;
    if (Shape == 0) // OFF
    {
        for (int i = 0; i < NumofPoints; i++) 
        {
            waveform[i] = (0.0f / 2.0f + 1.0f)/ Vdda * 4095;
        }
    
    }
    else if (Shape == 1) // SIN
    {
        for (int i = 0; i < NumofPoints; i++) 
        {
            waveform[i] = (2.0f * sinf(2*PI*i/NumofPoints) / 2.0f+1.0f)/ Vdda * 4095.0f;
        }
    }
    else if (Shape == 2) // TRI
    {
        for (int i = 0; i < NumofPoints; i++) 
        {
            waveform[i] = ((((float)i/NumofPoints - 0.5f) * 4.0f) / 2.0f + 1.0f)/Vdda * 4095.0f;
        }
    }
    else                // SQUARE
    {
        for (int i = 0; i < NumofPoints; i++) 
        {
            if (i<=NumofPoints /2 ) 
            {
                waveform[i] = (2.0f/2.0f+1.0f) / Vdda * 4095.0f;
            
            }
            else
            {
                waveform[i] = (-2.0f/2.0f+1.0f) / Vdda * 4095.0f;
            
            }
        }
    }
}