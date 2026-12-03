/*
 * uart_communication_fsm.c
 *
 *  Created on: Nov 18, 2026
 */

#include "uart_communication_fsm.h"

static char str[30];

void uart_communiation_fsm(void) {
  /* 1. Moore output function lambda_2(uart_status) */
  switch (uart_status) {
  case UART_READ_ADC:
    ADC_value = HAL_ADC_GetValue(&hadc1);
    break;

  case UART_SEND_ADC:
    HAL_UART_Transmit(&huart2, (void *)str,
                      (uint16_t)sprintf(str, "\r\n!ADC=%lu#\r\n", ADC_value),
                      1000);
    setTimer1(3000);
    break;

  case UART_WAIT_RST:
  case UART_WAIT_OK:
  default:
    break;
  }

  /* 2. Next-state transition function delta_2(uart_status, inputs) */
  switch (uart_status) {
  case UART_WAIT_RST:
    if (command_flag == 1) {
      command_flag = 0;
      if (command_data == CMD_RST) {
        uart_status = UART_READ_ADC;
      }
    }
    break;

  case UART_READ_ADC:
    uart_status = UART_SEND_ADC;
    break;

  case UART_SEND_ADC:
    uart_status = UART_WAIT_OK;
    break;

  case UART_WAIT_OK:
    if (command_flag == 1) {
      command_flag = 0;
      if (command_data == CMD_OK) {
        uart_status = UART_WAIT_RST;
      } else {
        uart_status = UART_SEND_ADC;
      }
    } else if (timer1_flag == 1) {
      uart_status = UART_SEND_ADC;
    }
    break;

  default:
    uart_status = UART_WAIT_RST;
    break;
  }
}
