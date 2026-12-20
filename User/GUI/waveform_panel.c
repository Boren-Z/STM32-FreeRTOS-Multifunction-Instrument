#include "lcd.h"
#include "scale_panel.h"
#include "vernier_panel.h"
#include "dmm.h"
#include "waveform_capture.h"

void Waveform_Panel_Repaint(void)
{
    WaveformParamTypeDef WaveformParamInit = {0};

    WaveformParamInit.CursorX1Pct = Get_X1_Vernier();
    WaveformParamInit.CursorX2Pct = Get_X2_Vernier();
    WaveformParamInit.CursorY1Pct = Get_Y1_Vernier();
    WaveformParamInit.CursorY2Pct = Get_Y2_Vernier();
    WaveformParamInit.XScale = Get_X_Scale();
    WaveformParamInit.YScale = Get_Y_Scale();
    WaveformParamInit.Trigger = DMM_GetData().Vtrigger;
    WaveformParamInit.Waveform = Waveform_Capture_GetWaveform();
    WaveformParamInit.WaveLength = Waveform_Capture_GetWaveformLength();
    WaveformParamInit.SampleRate = Waveform_Capture_GetSamplingRate();// Changed from 128000 to the calculated optimal sampling rate

    lcd_draw_waveform(&WaveformParamInit);

}




