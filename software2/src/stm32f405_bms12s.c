#include "stm32f405_bms12s.h"

void BoardBMS12S_LED_Init() {
	GPIO_InitTypeDef GPIO_InitStruct;

	/* Enable the GPIO_LED clock */
	LED_GPIO_CLK_ENABLE();

	/* Configure the GPIO_LED_G pin */
	GPIO_InitStruct.Pin = LED_G_GPIO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
	HAL_GPIO_Init(LED_G_GPIO_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN, GPIO_PIN_RESET);

	/* Configure the GPIO_LED_R pin */
	GPIO_InitStruct.Pin = LED_R_GPIO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
	HAL_GPIO_Init(LED_R_GPIO_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN, GPIO_PIN_RESET);
}

void BoardMBS12S_LED_G_On() {
	HAL_GPIO_WritePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN, GPIO_PIN_SET);
}

void BoardMBS12S_LED_G_Off() {
	HAL_GPIO_WritePin(LED_G_GPIO_PORT, LED_G_GPIO_PIN, GPIO_PIN_RESET);
}

void BoardMBS12S_LED_R_On() {
	HAL_GPIO_WritePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN, GPIO_PIN_SET);
}

void BoardMBS12S_LED_R_Off() {
	HAL_GPIO_WritePin(LED_R_GPIO_PORT, LED_R_GPIO_PIN, GPIO_PIN_RESET);
}
