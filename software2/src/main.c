/**
 ******************************************************************************
 * @file    Demonstrations/Src/main.c
 * @author  MCD Application Team
 * @brief   Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2016 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#include "error_bms.h"
//#include "uart_bms.h"

/** @addtogroup STM32F0xx_HAL_Demonstrations
 * @{
 */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
#ifndef BOARD_BMS12S
uint8_t BlinkSpeed = 0;
#endif

UART_HandleTypeDef uartHandle;
//__IO ITStatus UartReady = RESET;

char *aTxBuffer = "Abcd";

/* Private function prototypes -----------------------------------------------*/
static void SystemClock_Config(void);

/* Private functions ---------------------------------------------------------*/

/**
 * @brief  Main program
 * @param  None
 * @retval None
 */
int main(void) {

	/* STM32F0xx HAL library initialization:
	 - Configure the Flash prefetch
	 - Systick timer is configured by default as source of time base, but user
	 can eventually implement his proper time base source (a general purpose
	 timer for example or other time source), keeping in mind that Time base
	 duration should be kept 1ms since PPP_TIMEOUT_VALUEs are defined and
	 handled in milliseconds basis.
	 - Low Level Initialization
	 */
	HAL_Init();

	/* Configure the system clock to have a system clock = 48 Mhz */
	SystemClock_Config();

//	USART1_UART_Init();

	BoardBMS12S_LED_Init();

#ifdef BOARD_BMS12S
	for (uint8_t i = 0u; i < 4; i++) {
		BoardMBS12S_LED_G_On();
		BoardMBS12S_LED_R_Off();
		HAL_Delay(250);
		BoardMBS12S_LED_G_Off();
		BoardMBS12S_LED_R_On();
		HAL_Delay(250);
	}
	BoardMBS12S_LED_R_Off();
#else
	for (uint8_t i = 0u; i < 2; i++) {
		BoardMBS12S_LED_G_On();
		BoardMBS12S_LED_B_Off();
		HAL_Delay(250);
		BoardMBS12S_LED_G_Off();
		BoardMBS12S_LED_O_On();
		HAL_Delay(250);
		BoardMBS12S_LED_O_Off();
		BoardMBS12S_LED_R_On();
		HAL_Delay(250);
		BoardMBS12S_LED_R_Off();
		BoardMBS12S_LED_B_On();
		HAL_Delay(250);
	}
	BoardMBS12S_LED_B_Off();
#endif /* BOARD_BMS12S */


	uartHandle.Instance = USART1;
	uartHandle.Init.BaudRate = 9600;
	uartHandle.Init.WordLength = UART_WORDLENGTH_8B;
	uartHandle.Init.StopBits = UART_STOPBITS_1;
	uartHandle.Init.Parity = UART_PARITY_NONE;
	uartHandle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	uartHandle.Init.Mode = UART_MODE_TX_RX;
	uartHandle.Init.OverSampling = UART_OVERSAMPLING_16;

	if (HAL_UART_Init(&uartHandle) != HAL_OK) {
		Error_Handler();
	}

	HAL_Delay(20);
	if(uartHandle.gState == HAL_UART_STATE_READY) {
		BoardMBS12S_LED_G_On();
		BoardMBS12S_LED_R_On();
		HAL_Delay(1000);
		BoardMBS12S_LED_R_Off();
		BoardMBS12S_LED_G_Off();
	}
//#ifdef BOARD_BMS12S
//	while (1) {
//		BoardMBS12S_LED_G_On();
//		HAL_Delay(500);
//		BoardMBS12S_LED_G_Off();
//		HAL_Delay(500);
//	}

	while (1) {
		BoardMBS12S_LED_G_On();
		HAL_Delay(100);
		BoardMBS12S_LED_G_Off();
		HAL_Delay(900);

		if (HAL_UART_Transmit_IT(&uartHandle, (uint8_t*) aTxBuffer, 4)
				!= HAL_OK) {
//		if (HAL_UART_Transmit(&UartHandle, (uint8_t*) aTxBuffer, 4u, 100u)
//						!= HAL_OK) {
			Error_Handler();
		} else {
			for (uint8_t i = 0; i < 3; i++) {
				BoardMBS12S_LED_G_On();
				HAL_Delay(50);
				BoardMBS12S_LED_G_Off();
				HAL_Delay(50);
			}
		}

//		while (1) {
//			BoardMBS12S_LED_G_On();
//			HAL_Delay(500);
//			BoardMBS12S_LED_G_Off();
//			HAL_Delay(500);
//		}

//		HAL_Delay(1000);
//		BoardMBS12S_LED_G_On();
//
//		if (HAL_UART_Transmit_DMA(&UartHandle, (uint8_t*) aTxBuffer,
//				sizeof(aTxBuffer)) != HAL_OK) {
//			Error_Handler();
//		}
//
//		while(1){
//			HAL_Delay(200);
//		}

//		UART_SendString("Hello\r\n");
	}
//#else
//	// TODO For discovery board
//	while(1){
//		HAL_Delay(10);
//	}
//#endif
}

// We can test if the callback gets called
// Not sure how HAL delay will work in an interrupt context
//void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
//	for(uint8_t i = 0 ; i < 2 ; i++) {
//		BoardMBS12S_LED_G_On();
//		BoardMBS12S_LED_R_On();
//		HAL_Delay(50);
//		BoardMBS12S_LED_R_Off();
//		BoardMBS12S_LED_G_Off();
//		HAL_Delay(50);
//	}
//}

/**
 * @brief  System Clock Configuration
 *         The system Clock is configured as follow :
 *            System Clock source            = PLL (HSE)
 *            SYSCLK(Hz)                     = 48000000
 *            HCLK(Hz)                       = 48000000
 *            AHB Prescaler                  = 1
 *            APB1 Prescaler                 = 1
 *            HSE Frequency(Hz)              = 8000000
 *            PREDIV                         = 1
 *            PLLMUL                         = 6
 *            Flash Latency(WS)              = 1
 * @param  None
 * @retval None
 */

/**
 * @brief  System Clock Configuration
 *         The system Clock is configured as follow :
 *            System Clock source            = PLL (HSE)
 *            SYSCLK(Hz)                     = 168000000
 *            HCLK(Hz)                       = 168000000
 *            AHB Prescaler                  = 1
 *            APB1 Prescaler                 = 4
 *            APB2 Prescaler                 = 2
 *            HSE Frequency(Hz)              = 8000000
 *            PLL_M                          = 8
 *            PLL_N                          = 336
 *            PLL_P                          = 2
 *            PLL_Q                          = 7
 *            VDD(V)                         = 3.3
 *            Main regulator output voltage  = Scale1 mode
 *            Flash Latency(WS)              = 5
 * @param  None
 * @retval None
 */
static void SystemClock_Config(void) {

#ifdef BOARD_BMS12S
//	RCC_ClkInitTypeDef RCC_ClkInitStruct;
//	RCC_OscInitTypeDef RCC_OscInitStruct;
//
//	/* Enable HSE Oscillator and Activate PLL with HSE as source */
//	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
//	RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
//	RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
//	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
//		Error_Handler();
//	}
//
//	/* Select PLL as system clock source and configure the HCLK and PCLK1 clocks dividers */
//	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
//			| RCC_CLOCKTYPE_PCLK1);
//	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
//	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) {
//		Error_Handler();
//	}

	RCC_ClkInitTypeDef RCC_ClkInitStruct;
	RCC_OscInitTypeDef RCC_OscInitStruct;

	/* Enable Power Control clock */
	__HAL_RCC_PWR_CLK_ENABLE();

	/* The voltage scaling allows optimizing the power consumption when the device is
	 clocked below the maximum system frequency, to update the voltage scaling value
	 regarding system frequency refer to product datasheet.  */
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

	/* Enable HSE Oscillator and activate PLL with HSE as source */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLM = 8;
	RCC_OscInitStruct.PLL.PLLN = 336;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
	RCC_OscInitStruct.PLL.PLLQ = 7;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
		Error_Handler();
	}

	/* Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2
	 clocks dividers */
	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) {
		Error_Handler();
	}

	/* STM32F405x/407x/415x/417x Revision Z and upper devices: prefetch is supported  */
	if (HAL_GetREVID() >= 0x1001) {
		/* Enable the Flash prefetch */
		__HAL_FLASH_PREFETCH_BUFFER_ENABLE();
	}





//	  // Enable Power Control clock
//	  __PWR_CLK_ENABLE();
//
//	  // The voltage scaling allows optimizing the power consumption when the
//	  // device is clocked below the maximum system frequency, to update the
//	  // voltage scaling value regarding system frequency refer to product
//	  // datasheet.
//	  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
//
//
//	  RCC_OscInitTypeDef RCC_OscInitStruct;
//
//	#if defined(HSE_VALUE) && (HSE_VALUE != 0)
//	  // Enable HSE Oscillator and activate PLL with HSE as source.
//	  // This is tuned for STM32F4-DISCOVERY; update it for your board.
//	  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//	  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//	  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
//	  // This assumes the HSE_VALUE is a multiple of 1 MHz. If this is not
//	  // your case, you have to recompute these PLL constants.
//	  // TEST
//	//  RCC_OscInitStruct.PLL.PLLM = (HSE_VALUE/1000000u);
//	//  RCC_OscInitStruct.PLL.PLLM = 8;
//	  // TEST
//	  RCC_OscInitStruct.PLL.PLLM = 8;
//
//	#else
//	  // Use HSI and activate PLL with HSI as source.
//	  // This is tuned for NUCLEO-F411; update it for your board.
//	  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
//	  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
//	  // 16 is the average calibration value, adjust for your own board.
//	  RCC_OscInitStruct.HSICalibrationValue = 16;
//	  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
//	  // This assumes the HSI_VALUE is a multiple of 1 MHz. If this is not
//	  // your case, you have to recompute these PLL constants.
//	  RCC_OscInitStruct.PLL.PLLM = (HSI_VALUE/1000000u);
//	#endif
//
//	  RCC_OscInitStruct.PLL.PLLN = 336;
//	#if defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F411xE)
//	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4; /* 84 MHz */
//	#elif defined(STM32F427xx) || defined(STM32F437xx) || defined(STM32F429xx) || defined(STM32F439xx)
//	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
//	#elif defined(STM32F405xx) || defined(STM32F415xx) || defined(STM32F407xx) || defined(STM32F417xx)
//	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
//	#elif defined(STM32F446xx)
//	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
//	#else
//	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4; /* 84 MHz, conservative */
//	#endif
//	  RCC_OscInitStruct.PLL.PLLQ = 7; /* To make USB work. */
//	  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//	  HAL_RCC_OscConfig(&RCC_OscInitStruct);
//
//	  RCC_ClkInitTypeDef RCC_ClkInitStruct;
//	  // Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2
//	  // clocks dividers
//	  RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
//	      | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
//	  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//	#if defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F411xE)
//	  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//	  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
//	  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
//	  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
//	#else
//	  // This is expected to work for most large cores.
//	  // Check and update it for your own configuration.
//	  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//	  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
//	  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
//	  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5);
//	#endif
//
//	  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
//
//	  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);







//	RCC_ClkInitTypeDef RCC_ClkInitStruct;
//	RCC_OscInitTypeDef RCC_OscInitStruct;
//
//	/* Enable Power Control clock */
//	__HAL_RCC_PWR_CLK_ENABLE();
//
//	/* The voltage scaling allows optimizing the power consumption when the device is
//	 clocked below the maximum system frequency, to update the voltage scaling value
//	 regarding system frequency refer to product datasheet.  */
//	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);
//
//	/* Enable HSE Oscillator and activate PLL with HSE as source */
//	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
//	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
//	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
//	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
//	RCC_OscInitStruct.PLL.PLLM = 8;
//	RCC_OscInitStruct.PLL.PLLN = 336;
//	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
//	RCC_OscInitStruct.PLL.PLLQ = 7;
//	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
//		Error_Handler();
//	}
//
//	/* Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2
//	 clocks dividers */
//	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
//			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
//	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
//	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
//	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
//	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
//	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) {
//		Error_Handler();
//	}

#else
	// Enable Power Control clock
	__PWR_CLK_ENABLE()
	;

	// The voltage scaling allows optimizing the power consumption when the
	// device is clocked below the maximum system frequency, to update the
	// voltage scaling value regarding system frequency refer to product
	// datasheet.
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

	RCC_OscInitTypeDef RCC_OscInitStruct;

#if defined(HSE_VALUE) && (HSE_VALUE != 0)
	// Enable HSE Oscillator and activate PLL with HSE as source.
	// This is tuned for STM32F4-DISCOVERY; update it for your board.
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	// This assumes the HSE_VALUE is a multiple of 1 MHz. If this is not
	// your case, you have to recompute these PLL constants.
	// TEST
	//  RCC_OscInitStruct.PLL.PLLM = (HSE_VALUE/1000000u);
	//  RCC_OscInitStruct.PLL.PLLM = 8;
	// TEST
	RCC_OscInitStruct.PLL.PLLM = 8;

#else
	  // Use HSI and activate PLL with HSI as source.
	  // This is tuned for NUCLEO-F411; update it for your board.
	  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
	  // 16 is the average calibration value, adjust for your own board.
	  RCC_OscInitStruct.HSICalibrationValue = 16;
	  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
	  // This assumes the HSI_VALUE is a multiple of 1 MHz. If this is not
	  // your case, you have to recompute these PLL constants.
	  RCC_OscInitStruct.PLL.PLLM = (HSI_VALUE/1000000u);
	#endif

	RCC_OscInitStruct.PLL.PLLN = 336;
#if defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F411xE)
	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4; /* 84 MHz */
	#elif defined(STM32F427xx) || defined(STM32F437xx) || defined(STM32F429xx) || defined(STM32F439xx)
	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
	#elif defined(STM32F405xx) || defined(STM32F415xx) || defined(STM32F407xx) || defined(STM32F417xx)
	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
	#elif defined(STM32F446xx)
	  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; /* 168 MHz */
	#else
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4; /* 84 MHz, conservative */
#endif
	RCC_OscInitStruct.PLL.PLLQ = 7; /* To make USB work. */
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	HAL_RCC_OscConfig(&RCC_OscInitStruct);

	RCC_ClkInitTypeDef RCC_ClkInitStruct;
	// Select PLL as system clock source and configure the HCLK, PCLK1 and PCLK2
	// clocks dividers
	RCC_ClkInitStruct.ClockType = (RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK
			| RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2);
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
#if defined(STM32F401xC) || defined(STM32F401xE) || defined(STM32F411xE)
	  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
	  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
	  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2);
	#else
	// This is expected to work for most large cores.
	// Check and update it for your own configuration.
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
	HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5);
#endif

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
#endif /* BOARD_BMS12S */

}

#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif

/**
 * @}
 */
