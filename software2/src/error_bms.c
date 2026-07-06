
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
		BoardMBS12S_LED_R_On();
		HAL_Delay(50);
		BoardMBS12S_LED_R_Off();
		HAL_Delay(450);
	}
}
