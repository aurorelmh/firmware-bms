
//#ifdef BOARD_BMS12S
#include "stm32f405_bms12s.h"
//#endif

/**
 * @brief  This function is executed in case of error occurrence.
 * @param  None
 * @retval None
 */
void Error_Handler() {
	/* User may add here some code to deal with this error */

	while (1) {
		BoardBMS12S_LED_R_On();
		HAL_Delay(50);
		BoardBMS12S_LED_R_Off();
		HAL_Delay(450);
	}
}

/**
 * @brief  This function is executed when debugging an error occurence,
 *         each LED pattern is a different peripheral state.
 * @param  status current status of the peripheral.
 * @retval None
 */
void Error_Handler_LED(HAL_StatusTypeDef status) {
	BoardBMS12S_LED_G_On();
	HAL_Delay(250);
	BoardBMS12S_LED_R_On();
	HAL_Delay(250);
	BoardBMS12S_LED_G_Off();
	HAL_Delay(250);
	BoardBMS12S_LED_R_Off();
	HAL_Delay(500);

	if(status == HAL_OK) {
		for (int i = 0 ; i < 2 ; i ++) {
			BoardBMS12S_LED_G_On();
			HAL_Delay(500);
			BoardBMS12S_LED_G_Off();
			HAL_Delay(500);
		}
	}

	else if(status == HAL_ERROR) {
		for (int i = 0 ; i < 2 ; i ++) {
			BoardBMS12S_LED_R_On();
			HAL_Delay(500);
			BoardBMS12S_LED_R_Off();
			HAL_Delay(500);
		}
	}

	else if(status == HAL_BUSY) {
		for (int i = 0 ; i < 4 ; i ++) {
			BoardBMS12S_LED_G_On();
			HAL_Delay(250);
			BoardBMS12S_LED_G_Off();
			HAL_Delay(250);
		}
	}

	else if(status == HAL_TIMEOUT) {
		for (int i = 0 ; i < 4 ; i ++) {
			BoardBMS12S_LED_R_On();
			HAL_Delay(250);
			BoardBMS12S_LED_R_Off();
			HAL_Delay(250);
		}
	}

	else {
		for (int i = 0 ; i < 2 ; i ++) {
			BoardBMS12S_LED_G_On();
			BoardBMS12S_LED_R_Off();
			HAL_Delay(250);
			BoardBMS12S_LED_G_Off();
			BoardBMS12S_LED_R_On();
			HAL_Delay(250);
			BoardBMS12S_LED_R_Off();
		}
	}
	
	HAL_Delay(1000);
}
