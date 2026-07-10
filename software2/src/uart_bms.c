#include "uart_bms.h"

UART_HandleTypeDef uart;

/**
  * @brief  Configuration and initialization of UART peripheral.
  * @param  uart pointer to an UART_HandleTypeDef structure.
  * @retval none
  */
void BoardBMS12S_UART_Start() {
    /* Configure the UART peripheral */
	uart.Instance = USARTx;
	uart.Init.BaudRate = 9600;
	uart.Init.WordLength = UART_WORDLENGTH_8B;
	uart.Init.StopBits = UART_STOPBITS_1;
	uart.Init.Parity = UART_PARITY_NONE;
	uart.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	uart.Init.Mode = UART_MODE_TX_RX;
	uart.Init.OverSampling = UART_OVERSAMPLING_16;

    /* Initialize the UART peripheral */
	Error_Handler_LED(HAL_UART_Init(&uart));
	HAL_Delay(20);

    /* Check that UART is ready to send */
	if(uart.gState == HAL_UART_STATE_READY) {
		BoardBMS12S_LED_G_On();
		BoardBMS12S_LED_R_On();
		HAL_Delay(1000);
		BoardBMS12S_LED_R_Off();
		BoardBMS12S_LED_G_Off();
	}
};

/**
  * @brief  Transmission of a packet via UART peripheral.
  * @param  uart pointer to a UART_HandleTypeDef structure 
  *         configured for the specified UART.
  * @param  buffer buffer that contains data to send.
  * @retval none
  */
void BoardBMS12S_UART_Send(char * buffer) {
	if (HAL_UART_Transmit_IT(&uart, (uint8_t*) buffer, strlen(buffer)) != HAL_OK) {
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

/**
  * @brief  Conversion from status to string.
  * @param  status enum item for peripheral status.
  * @retval string containing status
  */
char * StatusToString(HAL_StatusTypeDef status) {
	switch(status) {
		case HAL_OK :
			return "HAL_OK\r\n";
		case HAL_ERROR :
			return "HAL_ERROR\r\n";
		case HAL_BUSY :
			return "HAL_BUSY\r\n";
		case HAL_TIMEOUT :
			return "HAL_TIMEOUT\r\n";
		default :
			return "uh-oh\r\n";
	}
}

/**
  * @brief  Send packet via UART, handling the startup of the peripheral if needed.
  * @param  packet pointer to a string to send via UART.
  * @retval none
  */
void BoardBMS12S_Print(char * packet) {
	if (uart.gState != HAL_UART_STATE_READY) {
		BoardBMS12S_UART_Start();
	}
	BoardBMS12S_UART_Send(packet);
}