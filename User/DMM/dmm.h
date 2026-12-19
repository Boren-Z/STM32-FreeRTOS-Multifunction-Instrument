#ifndef DMM_H
#define DMM_H

#include <stdint.h>



#define VREFINT     1.20f // Internal reference voltage

typedef struct {
    /*
     * 0 -- 50 V; 1 -- 10 V;  2 -- 2 V;
     * 3 -- 1 kΩ; 4 -- 10 kΩ; 5 -- 100 kΩ; 6 -- 1 MΩ;
     */
    uint8_t Range;

    float Value;    // Measured value

    float Vdda;     // Supply voltage

    float Vpwr;     

    float Vtrigger; 
} DMM_Data_t;

void DMM_Init(void);

DMM_Data_t DMM_GetData(void);


DMM_Data_t DMM_GetDataFromISR(void);
#endif // DMM_H
