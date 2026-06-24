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

//#include "ledpwm.h"
//#include "comm_usb.h"
//#include "ledpwm.h"
//#include "terminal.h"
#include "hw.h"
#include "app.h"
//#include "packet.h"
//#include "commands.h"
//#include "timeout.h"
//#include "comm_can.h"
//#include "led_external.h"
//#include "utils.h"
#include "timer.h"
//#include "imu.h"
//#include "flash_helper.h"
//#include "shutdown.h"

int main(void) {
	halInit();
	chSysInit();

	HW_EARLY_INIT();

	chThdSleepMilliseconds(100);

	hw_init_gpio();
	LED_RED_OFF();
	LED_GREEN_OFF();

	timer_init();

	// LED Hello
	LED_RED_ON();
	LED_GREEN_ON();
	chThdSleepMilliseconds(750);
	LED_RED_OFF();
	LED_GREEN_OFF();
	chThdSleepMilliseconds(250);


	for (;;) {
		LED_GREEN_OFF();
		chThdSleepMilliseconds(800);
		LED_GREEN_ON();
		chThdSleepMilliseconds(200);

		//	app_uartcomm_send_packet((unsigned char *) buf, 5);
	}
}
