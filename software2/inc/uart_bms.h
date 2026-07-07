#include "stm32f4xx_hal.h"
#include "stm32f405_bms12s.h"
#include "error_bms.h"
#include <string.h>

void BoardBMS12S_UART_Start(UART_HandleTypeDef * uartHandle);
void BoardBMS12S_UART_Send(UART_HandleTypeDef * uartHandle, char * aTxBuffer);