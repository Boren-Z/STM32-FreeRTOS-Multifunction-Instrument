#ifndef DMM_H
#define DMM_H

#include <stdint.h>

typedef struct {
    /*
     *   1 -- 50 V; 2 -- 10  V; 3 -- 2    V; 4 -- Resistor;
     *   5 -- 1k Ω; 6 -- 10k Ω; 7 -- 100k Ω; 8 -- 1M Ω;
    */
    uint8_t Range;

    float Value; //测量值

    float Vdda; //供电电压

    float Vpwr; //稳压电源当前电压

    float Vtrigger;//触发电压
} DMM_Data_t;

void DMM_Init(void);

DMM_Data_t DMM_GetData(void);


DMM_Data_t DMM_GetDataFromISR(void);
#endif // DMM_H
