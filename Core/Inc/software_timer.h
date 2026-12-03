/*
 * software_timer.h
 *
 *  Created on: Nov 18, 2026
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

extern volatile int timer0_flag;
extern volatile int timer1_flag;

void setTimer0(int duration);
void setTimer1(int duration);
void timer_run(void);
void timer_run1(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
