#include "main.h"
#include <math.h>
#include <string.h>
#include "dmm.h"
#include "stm32f1xx_hal_dac.h"

#define PI  3.141592653589793238462643383279

static uint16_t waveform[1000];// Stores up to 1000 points per period

extern TIM_HandleTypeDef htim5;
extern DAC_HandleTypeDef hdac;

static void Waveform_Generator_SetDACSamplingRate(uint32_t SamplingRate);
static void Waveform_Generator_Info_Prepare(int Shape, uint32_t NumofPoints);


void Waveform_Generator_Reload(int Shape, float Freq)
{
    
    HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);// Stop the DAC before reloading


    uint32_t SamplingRate, NumofPoints = 1000;// Calculate the sampling rate and the number of points per period

    SamplingRate = Freq * 1000;

    if (SamplingRate > 500e3) 
    {
        SamplingRate = 500e3;
        NumofPoints = SamplingRate / Freq;
    }// Clamp
    Waveform_Generator_SetDACSamplingRate(SamplingRate);// Set the sampling rate

    
    Waveform_Generator_Info_Prepare(Shape, NumofPoints);// Prepare the waveform data

    HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t *)waveform, NumofPoints, DAC_ALIGN_12B_R);// Start the DAC after the data is filled in
}

// Same method as setting the waveform capture sampling rate
static void Waveform_Generator_SetDACSamplingRate(uint32_t SamplingRate)
{
    if (SamplingRate > 500e3) SamplingRate = 500e3;

    uint32_t PSC = 0;
    uint32_t ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;// Explicit type cast

    while (ARR > (pow(2, 16) - 1)) // Maximum ARR of the timer
    {
        PSC ++;// If ARR exceeds the limit, increase PSC to bring it back
        ARR = (uint32_t)roundf(72.0e6f / SamplingRate / (PSC + 1)) - 1;
    }

    HAL_TIM_Base_Stop(&htim5);

    __HAL_TIM_SET_PRESCALER(&htim5, PSC);
    __HAL_TIM_SET_AUTORELOAD(&htim5, ARR);

    __HAL_TIM_SET_COUNTER(&htim5, 0);
    htim5.Instance->EGR = TIM_EGR_UG;   // Generate an update event immediately so that PSC takes effect at once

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
    else if (Shape == 2) // TRI (sawtooth)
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
            if (i<NumofPoints /2 ) 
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