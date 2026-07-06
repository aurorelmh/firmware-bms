

#ifndef STM32F405_BMS12S
#define STM32F405_BMS12S

#include "stm32f4xx_hal.h"

#ifdef BOARD_BMS12S
#define LED_G_GPIO_PIN				GPIO_PIN_1
#define LED_G_GPIO_PORT				GPIOC
#define LED_R_GPIO_PIN				GPIO_PIN_2
#define LED_R_GPIO_PORT				GPIOC

#define LED_GPIO_CLK_ENABLE()           __HAL_RCC_GPIOC_CLK_ENABLE()
#else
#define LED_G_GPIO_PIN				GPIO_PIN_12
#define LED_G_GPIO_PORT				GPIOD
#define LED_R_GPIO_PIN				GPIO_PIN_13
#define LED_R_GPIO_PORT				GPIOD

#define LED_GPIO_CLK_ENABLE()           __HAL_RCC_GPIOD_CLK_ENABLE()
#endif /* BOARD_BMS12S */



void BoardBMS12S_LED_Init();

void BoardMBS12S_LED_G_On();

void BoardMBS12S_LED_G_Off();

void BoardMBS12S_LED_R_On();

void BoardMBS12S_LED_R_Off();

#endif /* STM32F405_BMS12S */
