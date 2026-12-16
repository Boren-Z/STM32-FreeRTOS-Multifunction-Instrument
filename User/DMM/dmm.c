#include "main.h"
#include "FreeRTOS.h"
#include "portmacro.h"
#include "task.h"
#include "queue.h"
#include "dmm.h"
#include <string.h>
#include <stdio.h>

static QueueHandle_t xMailboxForDMM;

/*
 * @brief: 初始化DMM模块
 * @Boren-Z
*/
void DMM_Init(void)
{
    xMailboxForDMM = xQueueCreate(1, sizeof(DMM_Data_t));
}


/*
 * @brief: 获取挡位的测量结果
 *@Boren-Z
*/
DMM_Data_t DMM_GetData(void)
{
    DMM_Data_t data = {0};

    xQueuePeek(xMailboxForDMM, &data, 0);// 完全不需要等待，只看一眼。

    return data;
}

