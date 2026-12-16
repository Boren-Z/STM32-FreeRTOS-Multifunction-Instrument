#ifndef TASK_KEY_TASK_H_
#define TASK_KEY_TASK_H_

/**
 * @brief  应用按钮任务，该任务用于检测按键状态，并在按键被按下时通过UART发送提示信息。
 * @param  pvParameters: 任务参数（未使用，如果需要传入参数，则以地址传入）
 * @retval None
 */
void vKey_Task(void *pvParameters);


#endif /* TASK_KEY_TASK_H_ */
