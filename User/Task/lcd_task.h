#ifndef TASK_LCD_TASK_H_
#define TASK_LCD_TASK_H_

#include "event_groups.h"

#define DMM_LABEL_RAPAINT_BIT         ((EventBits_t)(0x01 << 0))

#define PWR_LABEL_RAPAINT_BIT         ((EventBits_t)(0x01 << 1))

#define SIGGEN_PANEL_RAPAINT_BIT      ((EventBits_t)(0x01 << 2))

#define RUNTYPE_PANEL_RAPAINT_BIT     ((EventBits_t)(0x01 << 3))

#define SCALE_PANEL_RAPAINT_BIT       ((EventBits_t)(0x01 << 4))

#define SCALE_LABEL_RAPAINT_BIT       ((EventBits_t)(0x01 << 5))

#define VERNIER_PANEL_RAPAINT_BIT     ((EventBits_t)(0x01 << 6))

#define WAVEFORM_PANEL_RAPAINT_BIT    ((EventBits_t)(0x01 << 7))

#define VERNIER_LABEL_RAPAINT_BIT     ((EventBits_t)(0x01 << 8))

#define ALL_LABELS_RAPAINT_BITS_READY ( DMM_LABEL_RAPAINT_BIT | PWR_LABEL_RAPAINT_BIT | SIGGEN_PANEL_RAPAINT_BIT |  RUNTYPE_PANEL_RAPAINT_BIT | SCALE_PANEL_RAPAINT_BIT | SCALE_LABEL_RAPAINT_BIT | VERNIER_PANEL_RAPAINT_BIT | WAVEFORM_PANEL_RAPAINT_BIT | VERNIER_LABEL_RAPAINT_BIT)

void LCDTask_Init(void);
void vLCD_Task(void *pvParameters);

#endif /* TASK_LCD_TASK_H_ */
