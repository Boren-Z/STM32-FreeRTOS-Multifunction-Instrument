#include "main.h"
#include <string.h>
#include <stdio.h>
#include "Key.h"

/**
  * @brief  Manage multiple keys through handles. This avoids writing a separate scan
  *         function for each key and reduces redundant code.
  */

/**
  * @brief  Initialize the previous and current states of the key.
  * @param  keyHandle: key handle, containing the GPIO port and pin of the key
  * @retval None
  */
void Key_Init(KeyHandle_TypeDef* keyHandle)
{
    keyHandle->previous = GPIO_PIN_SET;	// Previous key state
    keyHandle->current = GPIO_PIN_SET; 	// Current key state
}

/**
  * @brief  Scan the key state.
  * @param  keyHandle: key handle, containing the GPIO port and pin of the key
  * @retval None
  */
void Key_Scan(KeyHandle_TypeDef* keyHandle)
{	
	// Read the current key state from its GPIO port and pin
    keyHandle->current = HAL_GPIO_ReadPin(keyHandle->GPIO_Port, keyHandle->GPIO_Pin);
	// The key changed from pressed to not pressed
	if(keyHandle->previous == GPIO_PIN_RESET && keyHandle->current == GPIO_PIN_SET)		
	{
		if(keyHandle->KeyCallback != NULL)
		{
			keyHandle->KeyCallback();	            // Call the key release callback
		}	
	}
	keyHandle->previous = keyHandle->current; // Update 
}

