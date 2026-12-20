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

static SemaphoreHandle_t xSemaphrForDMA;	// Signals that the DMA transfer of LCD data is complete
EventGroupHandle_t xEventGroupForLCD;		// Needs to be accessed externally


static void BacklightControl(uint8_t on);
static void Reset(void);
static void SendCommand(uint8_t Cmd);
static void SendData(uint8_t *pData, uint16_t Size);

/**
 * @brief  Initialize the LCD task.
 * @param  None
 * @retval None
 */
void LCDTask_Init(void)
{
	xSemaphrForDMA = xSemaphoreCreateBinary();

	LCD_InitTypeDef	LCD_InitStruct = {0};
	LCD_InitStruct.back_light_control_callback = BacklightControl;
	LCD_InitStruct.reset_callback = Reset;
	LCD_InitStruct.send_command_callback = SendCommand;
	LCD_InitStruct.send_data_callback = SendData;

	lcd_init(&LCD_InitStruct);

	xEventGroupForLCD = xEventGroupCreate();		// Create the event group for repainting the UI on demand
}



/**
 * @brief  Task code of the LCD task.
 * @param  pvParameters: task parameter
 * @retval None
 */
void vLCD_Task(void *pvParameters)
{
	lcd_clear();

	xEventGroupSetBits(xEventGroupForLCD, ALL_LABELS_RAPAINT_BITS_READY);

	/* New design: repaint on demand */

	for (; ; ) 
	{	/* Uses the event group to wait for bits; runs as soon as any one item is ready */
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

		if (bits & SCALE_PANEL_RAPAINT_BIT) // epaint the scale panel
		{
			Scale_Panel_Repaint();
		}

		if (bits & SCALE_LABEL_RAPAINT_BIT) // epaint the scale panel
		{
			Scale_Label_Repaint();
		}
		if (bits & VERNIER_PANEL_RAPAINT_BIT) // epaint the scale panel
		{
			Vernier_Panel_Repaint();
		}
		if (bits & WAVEFORM_PANEL_RAPAINT_BIT) // epaint the scale panel
		{
			Waveform_Panel_Repaint();
		}
		if (bits & VERNIER_LABEL_RAPAINT_BIT) // epaint the scale panel
		{
			Vernier_Label_Repaint();
		}
	}

}

/**
 * @brief  Control the LCD backlight.
 * @param  on: backlight on or off
 * @retval None
 */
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


/**
 * @brief  Reset the LCD.
 * @param  None
 * @retval None
 */
static void Reset(void)
{
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
	HAL_Delay(1);
	HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
	HAL_Delay(5);
}

/**
 * @brief  Send a command. Different commands are executed according to the datasheet.
 * @param  Cmd - command byte to send
 * @retval None
 */
static void SendCommand(uint8_t Cmd)
{
	extern SPI_HandleTypeDef hspi1;

	HAL_GPIO_WritePin(LCD_Receive_Send_GPIO_Port, LCD_Receive_Send_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &Cmd, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}



/**
 * @brief  Send data, transferred by DMA.
 * @param  pData - array of data to send
 * @param  Size - length of the array
 * @retval None
 */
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



/**
 * @brief  SPI transmit complete callback. Checks whether a higher-priority task has been unblocked.
 * @param  *hspi
 * @retval None
 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		BaseType_t xHigherPirorityTaskWoken = pdFALSE;

		xSemaphoreGiveFromISR(xSemaphrForDMA, &xHigherPirorityTaskWoken);

		portYIELD_FROM_ISR(xHigherPirorityTaskWoken);
	}
}

