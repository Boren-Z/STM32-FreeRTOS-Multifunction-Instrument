#ifndef __WAVEFORM_CAPTURE_H
#define __WAVEFORM_CAPTURE_H


#include <stdint.h>
float *Waveform_Capture_GetWaveform(void);

void Waveform_Capture_Init(void);

int Waveform_Capture_GetWaveformLength(void);

void Waveform_Capture_SetSamplingRate(uint32_t SamplingRate);

uint32_t Waveform_Capture_GetSamplingRate(void);

#endif
