#include "uart_bms.h"


/**
  * @brief  Configuration and initialization of UART peripheral.
  * @param  uartHandle pointer to an UART_HandleTypeDef structure.
  * @retval none
  */
void BoardBMS12S_UART_Start(UART_HandleTypeDef * uartHandle) {
    /* Configure the UART peripheral */
	uartHandle->Instance = USARTx;
	uartHandle->Init.BaudRate = 9600;
	uartHandle->Init.WordLength = UART_WORDLENGTH_8B;
	uartHandle->Init.StopBits = UART_STOPBITS_1;
	uartHandle->Init.Parity = UART_PARITY_NONE;
	uartHandle->Init.HwFlowCtl = UART_HWCONTROL_NONE;
	uartHandle->Init.Mode = UART_MODE_TX_RX;
	uartHandle->Init.OverSampling = UART_OVERSAMPLING_16;

    /* Initialize the UART peripheral */
	if (HAL_UART_Init(uartHandle) != HAL_OK) {
		Error_Handler();
	}

	HAL_Delay(20);

    /* Check that UART is ready to send */
	if(uartHandle->gState == HAL_UART_STATE_READY) {
		BoardBMS12S_LED_G_On();
		BoardBMS12S_LED_R_On();
		HAL_Delay(1000);
		BoardBMS12S_LED_R_Off();
		BoardBMS12S_LED_G_Off();
	}
};

/**
  * @brief  Transmission of a packet via UART peripheral.
  * @param  uartHandle pointer to a UART_HandleTypeDef structure 
  *         configured for the specified UART.
  * @param  buffer buffer that contains data to send.
  * @retval none
  */
void BoardBMS12S_UART_Send(UART_HandleTypeDef * uartHandle, char * buffer) {
	if (HAL_UART_Transmit_IT(uartHandle, (uint8_t*) buffer, strlen(buffer)) != HAL_OK) {
		Error_Handler();
	}
	else {
		for (uint8_t i = 0; i < 3; i++) {
			BoardBMS12S_LED_G_On();
			HAL_Delay(50);
			BoardBMS12S_LED_G_Off();
			HAL_Delay(50);
		}
	}
};