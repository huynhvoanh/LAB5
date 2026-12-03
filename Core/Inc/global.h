/*
 * global.h
 *
 *  Created on: Nov 18, 2026
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "software_timer.h"
#include <stdio.h>

#define MAX_BUFFER_SIZE 30

/* Command values for command_data */
#define CMD_NONE 0
#define CMD_RST  1
#define CMD_OK   2

/* Command Parser Pure Moore Automaton states (q0..q9, F1 = {q7, q8}) */
#define PARSER_INIT       0
#define PARSER_GOT_START  1
#define PARSER_GOT_R      2
#define PARSER_GOT_RS     3
#define PARSER_GOT_RST    4
#define PARSER_GOT_O      5
#define PARSER_GOT_OK     6
#define PARSER_ACCEPT_RST 7
#define PARSER_ACCEPT_OK  8
#define PARSER_INVALID    9

/* UART Communication Pure Moore FSM states (s0..s3) */
#define UART_WAIT_RST     0
#define UART_READ_ADC     1
#define UART_SEND_ADC     2
#define UART_WAIT_OK      3

/* Peripheral handles defined in main.c */
extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

/* UART buffer variables (Program 1.4) */
extern uint8_t temp;
extern uint8_t buffer[MAX_BUFFER_SIZE];
extern uint8_t index_buffer;
extern volatile uint8_t buffer_flag;

/* Command parser outputs (Section 6.1) */
extern uint8_t command_flag;
extern uint8_t command_data;
extern int parser_status;

/* UART communication FSM variables (Section 6) */
extern int uart_status;
extern uint32_t ADC_value;

#endif /* INC_GLOBAL_H_ */
