/*
 Copyright 2016 - 2019 Benjamin Vedder	benjamin@vedder.se

 This file is part of the VESC firmware.

 The VESC firmware is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 The VESC firmware is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "ch.h"
#include "hal.h"
#include "stm32f4xx_conf.h"

#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

//#include "mc_interface.h"
//#include "mcpwm.h"
//#include "mcpwm_foc.h"
//#include "ledpwm.h"
#include "comm_usb.h"
//#include "ledpwm.h"
//#include "terminal.h"
#include "hw.h"
#include "app.h"
//#include "packet.h"
//#include "commands.h"
//#include "timeout.h"
//#include "comm_can.h"
//#include "ws2811.h"
//#include "led_external.h"
//#include "encoder.h"
//#include "servo_simple.h"
//#include "utils.h"
//#include "nrf_driver.h"
//#include "rfhelp.h"
//#include "spi_sw.h"
#include "timer.h"
//#include "imu.h"
#include "flash_helper.h"
//#if HAS_BLACKMAGIC
//#include "bm_if.h"
//#endif
//#include "shutdown.h"

/*
 * HW resources used:
 *
 * TIM1: mcpwm
 * TIM5: timer
 * TIM8: mcpwm
 * TIM3: servo_dec/Encoder (HW_R2)/servo_simple
 * TIM4: WS2811/WS2812 LEDs/Encoder (other HW)
 *
 * DMA/stream	Device		Function
 * 1, 2			I2C1		Nunchuk, temp on rev 4.5
 * 1, 7			I2C1		Nunchuk, temp on rev 4.5
 * 2, 4			ADC			mcpwm
 * 1, 0			TIM4		WS2811/WS2812 LEDs CH1 (Ch 1)
 * 1, 3			TIM4		WS2811/WS2812 LEDs CH2 (Ch 2)
 *
 */

// Private variables
//static THD_WORKING_AREA(periodic_thread_wa, 1024);
//static THD_WORKING_AREA(timer_thread_wa, 128);
//static THD_WORKING_AREA(flash_integrity_check_thread_wa, 256);
//
//static THD_FUNCTION(flash_integrity_check_thread, arg) {
//	(void)arg;
//
//	chRegSetThreadName("Flash check");
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_CRC, ENABLE);
//
//	for(;;) {
//		if (flash_helper_verify_flash_memory_chunk() == FAULT_CODE_FLASH_CORRUPTION) {
//			NVIC_SystemReset();
//		}
//
//		chThdSleepMilliseconds(6);
//	}
//}
//
//static THD_FUNCTION(periodic_thread, arg) {
//	(void)arg;
//
//	chRegSetThreadName("Main periodic");
//
//	for(;;) {
//		if (mc_interface_get_state() == MC_STATE_RUNNING) {
//			ledpwm_set_intensity(LED_GREEN, 1.0);
//		} else {
//			ledpwm_set_intensity(LED_GREEN, 0.2);
//		}
//
//		mc_fault_code fault = mc_interface_get_fault();
//		if (fault != FAULT_CODE_NONE) {
//			for (int i = 0;i < (int)fault;i++) {
//				ledpwm_set_intensity(LED_RED, 1.0);
//				chThdSleepMilliseconds(250);
//				ledpwm_set_intensity(LED_RED, 0.0);
//				chThdSleepMilliseconds(250);
//			}
//
//			chThdSleepMilliseconds(500);
//		} else {
//			ledpwm_set_intensity(LED_RED, 0.0);
//		}
//
//		if (mc_interface_get_state() == MC_STATE_DETECTING) {
//			commands_send_rotor_pos(mcpwm_get_detect_pos());
//		}
//
//		disp_pos_mode display_mode = commands_get_disp_pos_mode();
//
//		switch (display_mode) {
//		case DISP_POS_MODE_ENCODER:
//			commands_send_rotor_pos(encoder_read_deg());
//			break;
//
//		case DISP_POS_MODE_PID_POS:
//			commands_send_rotor_pos(mc_interface_get_pid_pos_now());
//			break;
//
//		case DISP_POS_MODE_PID_POS_ERROR:
//			commands_send_rotor_pos(utils_angle_difference(mc_interface_get_pid_pos_set(), mc_interface_get_pid_pos_now()));
//			break;
//
//		default:
//			break;
//		}
//
//		if (mc_interface_get_configuration()->motor_type == MOTOR_TYPE_FOC) {
//			switch (display_mode) {
//			case DISP_POS_MODE_OBSERVER:
//				commands_send_rotor_pos(mcpwm_foc_get_phase_observer());
//				break;
//
//			case DISP_POS_MODE_ENCODER_OBSERVER_ERROR:
//				commands_send_rotor_pos(utils_angle_difference(mcpwm_foc_get_phase_observer(), mcpwm_foc_get_phase_encoder()));
//				break;
//
//			default:
//				break;
//			}
//		}
//
//		chThdSleepMilliseconds(10);
//	}
//}
//
//static THD_FUNCTION(timer_thread, arg) {
//	(void)arg;
//
//	chRegSetThreadName("msec_timer");
//
//	for(;;) {
//		packet_timerfunc();
//		timeout_feed_WDT(THREAD_TIMER);
//		chThdSleepMilliseconds(1);
//	}
//}

// When assertions enabled halve PWM frequency. The control loop ISR runs 40% slower
//void assert_failed(uint8_t *file, uint32_t line) {
//	commands_printf("Wrong parameters value: file %s on line %d\r\n", file, line);
//	mc_interface_release_motor();
//	while (1) {
//		chThdSleepMilliseconds(1);
//	}
//}
int main(void) {
	halInit();
	chSysInit();

	HW_EARLY_INIT();

	chThdSleepMilliseconds(100);

	hw_init_gpio();
	LED_RED_OFF();
	LED_GREEN_OFF();

	LED_GREEN_ON();

	timer_init();
//	conf_general_init();

	// LED Hello
	LED_RED_ON();
	LED_GREEN_ON();
	chThdSleepMilliseconds(750);
	LED_RED_OFF();
	LED_GREEN_OFF();
	chThdSleepMilliseconds(250);


//	chThdSleepMilliseconds(10000);
#if COMM_USE_USB
//	LED_RED_ON();
//	chThdSleepMilliseconds(1000);
//	LED_RED_OFF();
	comm_usb_init();
#endif

//	LED_RED_ON();

	for (;;) {
		LED_GREEN_OFF();
		chThdSleepMilliseconds(800);
		LED_GREEN_ON();
		chThdSleepMilliseconds(200);

		//	app_uartcomm_send_packet((unsigned char *) buf, 5);
	}

//	if (flash_helper_verify_flash_memory() == FAULT_CODE_FLASH_CORRUPTION) {
//		// Loop here, it is not safe to run any code
//		while (1) {
//			chThdSleepMilliseconds(100);
//			LED_RED_ON();
//			chThdSleepMilliseconds(75);
//			LED_RED_OFF();
//		}
//	}

//	LED_GREEN_ON();

//	ledpwm_init();

//	mc_configuration mcconf;
//	conf_general_read_mc_configuration(&mcconf);
//
////	mc_interface_init(&mcconf);
//
//	commands_init();
//
//#if COMM_USE_USB
//	comm_usb_init();
//#endif
//
//#if CAN_ENABLE
//	comm_can_init();
//#endif
//

//	app_configuration appconf;
//	conf_general_read_app_configuration(&appconf);
//	app_set_configuration(&appconf);
//	hw_stop_i2c();
//	app_uartcomm_stop();
//	app_uartcomm_configure(115200, true);
//	app_uartcomm_start();
//	app_uartcomm_start_permanent();
//
//
//
//
//	// Threads
//	chThdCreateStatic(periodic_thread_wa, sizeof(periodic_thread_wa), NORMALPRIO, periodic_thread, NULL);
//	chThdCreateStatic(timer_thread_wa, sizeof(timer_thread_wa), NORMALPRIO, timer_thread, NULL);
//	chThdCreateStatic(flash_integrity_check_thread_wa, sizeof(flash_integrity_check_thread_wa), LOWPRIO, flash_integrity_check_thread, NULL);
//

//
//	timeout_init();
//	timeout_configure(appconf.timeout_msec, appconf.timeout_brake_current);
//	imu_init(&appconf.imu_conf);
//

//#ifdef HW_SHUTDOWN_HOLD_ON
//	shutdown_init();
//#endif

//	char * buf = "Hello";
//
//	for(;;) {
//		LED_GREEN_OFF();
//		chThdSleepMilliseconds(900);
//		LED_GREEN_ON();
//		chThdSleepMilliseconds(100);
//
//	//	app_uartcomm_send_packet((unsigned char *) buf, 5);
//	}
}
