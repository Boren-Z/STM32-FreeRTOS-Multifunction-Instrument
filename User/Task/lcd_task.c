#include "main.h"
#include "FreeRTOS.h"
#include "portmacro.h"
#include "projdefs.h"
#include "task.h"
#include "semphr.h"
#include "lcd.h"
#include "dmm_label.h"
#include "pwr_label.h"
#include "event_groups.h"
#include "lcd_task.h"
#include "signalgenerator_panel.h"
#include "run_type_panel.h"
#include "scale_panel.h"
#include "scale_label.h"
#include "vernier_panel.h"
#include "waveform_panel.h"
#include "vernier_label.h"

static SemaphoreHandle_t xSemaphrForDMA;
EventGroupHandle_t xEventGroupForLCD;		// 需要被外部调用


static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);

void LCDTask_Init(void)
{
	xSemaphrForDMA = xSemaphoreCreateBinary();

	LCD_InitTypeDef	LCD_InitStruct = {0};
	LCD_InitStruct.back_light_control_callback = BacklightControl;
	LCD_InitStruct.reset_callback = Reset;
	LCD_InitStruct.send_command_callback = SendCommand;
	LCD_InitStruct.send_data_callback = SendData;

	lcd_init(&LCD_InitStruct);

	xEventGroupForLCD = xEventGroupCreate();		// 创建按需重绘界面事件组
}

// @作用：LCD任务的任务代码
void vLCD_Task(void *pvParameters)
{
	lcd_clear();

	xEventGroupSetBits(xEventGroupForLCD, ALL_LABELS_RAPAINT_BITS_READY);

	/*新设计：按需重绘*/

	for (; ; ) 
	{	/*使用时间组等待比特位的特性，存在一个元素内的项目准备好了就启动*/
		EventBits_t bits = xEventGroupWaitBits(xEventGroupForLCD, ALL_LABELS_RAPAINT_BITS_READY, pdTRUE, pdFALSE, portMAX_DELAY);

		if (bits & DMM_LABEL_RAPAINT_BIT) 
		{
			DMMLabel_Repaint();
		}
		if (bits & PWR_LABEL_RAPAINT_BIT) 
		{
			PWRLabel_Repaint();
		}
		if (bits & SIGGEN_PANEL_RAPAINT_BIT) 
		{
			SignalGeneratorPanel_Repaint();
		}

		if (bits & RUNTYPE_PANEL_RAPAINT_BIT) 
		{
			Run_Type_Panel_Repaint();
		}

		if (bits & SCALE_PANEL_RAPAINT_BIT) //如果bit位从0变1,重绘缩放面板
		{
			Scale_Panel_Repaint();
		}

		if (bits & SCALE_LABEL_RAPAINT_BIT) //如果bit位从0变1,重绘缩放面板
		{
			Scale_Label_Repaint();
		}
		if (bits & VERNIER_PANEL_RAPAINT_BIT) //如果bit位从0变1,重绘缩放面板
		{
			Vernier_Panel_Repaint();
		}
		if (bits & WAVEFORM_PANEL_RAPAINT_BIT) //如果bit位从0变1,重绘缩放面板
		{
			Waveform_Panel_Repaint();
		}
		if (bits & VERNIER_LABEL_RAPAINT_BIT) //如果bit位从0变1,重绘缩放面板
		{
			Vernier_Label_Repaint();
		}
	}


	/*旧设计:全部重绘*/
	// #1. 绘制粉色背景
	// lcd_set_cursor(260, 8);
	// lcd_set_brush(0xff7bff);
	// lcd_fill_rect(60, 15);
	//
	// // #2. 绘制run mode字符串
	// lcd_set_cursor(262, 21);
	// lcd_set_pen(0x000000);
	// lcd_print_string("Run Mode");
	//
	// // #1. 绘制灰色背景
	// lcd_set_cursor(260, 23);
	// lcd_set_brush(0xcccccc);
	// lcd_fill_rect(60, 35);
	//
	// // #2. 绘制run mode字符串
	// lcd_set_cursor(262, 43);
	// lcd_set_pen(0x000000);
	// lcd_print_string("One-Shot");
	//
	// for(;;)
	// {
	// 	DMMLabel_Repaint();
	// 	PWRLabel_Repaint();
	// 	vTaskDelay(pdMS_TO_TICKS(200)); // 200ms 一次重新绘制
	// }
}

//
// @作用：控制LCD屏幕的背光
// @参数：On 0-熄灭背光 1-点亮背光
//
static void BacklightControl(uint8_t on)
{
	if(on == 0)
	{
		HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(LCD_BackLight_GPIO_Port, LCD_BackLight_Pin, GPIO_PIN_SET);
	}
}

//
// @作用：对LCD屏进行复位
//
static void Reset(void)
{
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
	HAL_Delay(5);
}

//
// @作用：发送命令
// @参数：Cmd - 要发送的命令字节
//
static void SendCommand(uint8_t Cmd)
{
	extern SPI_HandleTypeDef hspi1;

	HAL_GPIO_WritePin(LCD_Receive_Send_GPIO_Port, LCD_Receive_Send_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &Cmd, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

//
// @作用：发送数据
// @参数：pData - 要发送的数据的数组
// @参数：Size - 数组的长度
//
static void SendData(uint8_t *pData, uint16_t Size)
{
	extern SPI_HandleTypeDef hspi1;

	HAL_GPIO_WritePin(LCD_Receive_Send_GPIO_Port, LCD_Receive_Send_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
	// HAL_SPI_Transmit(&hspi1, pData, Size, HAL_MAX_DELAY);
	HAL_SPI_Transmit_DMA(&hspi1, pData, Size);
	xSemaphoreTake(xSemaphrForDMA, portMAX_DELAY);

	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		BaseType_t xHigherPirorityTaskWoken = pdFALSE;

		xSemaphoreGiveFromISR(xSemaphrForDMA, &xHigherPirorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPirorityTaskWoken);
	}
}

