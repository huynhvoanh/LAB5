/*
 * software_timer.c
 *
 *  Created on: Nov 18, 2026
 */

#include "software_timer.h"

static volatile int timer0_counter = 0;
static volatile int timer1_counter = 0;

volatile int timer0_flag = 0;
volatile int timer1_flag = 0;

/* TIM2 interrupt runs every 10 ms */
static const int cycle = 10;

void setTimer0(int duration) {
	timer0_counter = duration / cycle;
	timer0_flag = 0;
}

void setTimer1(int duration) {
	timer1_counter = duration / cycle;
	timer1_flag = 0;
}

void timer_run(void) {
	if (timer0_counter > 0) {
		timer0_counter--;
		if (timer0_counter == 0) {
			timer0_flag = 1;
		}
	}
}

void timer_run1(void) {
	if (timer1_counter > 0) {
		timer1_counter--;
		if (timer1_counter == 0) {
			timer1_flag = 1;
		}
	}
}
