
#ifdef BOARD_BMS12S
#include "stm32f405_bms12s.h"
#endif

/**
 * @brief  This function is executed in case of error occurrence.
 * @param  None
 * @retval None
 */
void Error_Handler() {
	/* User may add here some code to deal with this error */
	BoardMBS12S_LED_R_On();

	while (1) {
	}
}
