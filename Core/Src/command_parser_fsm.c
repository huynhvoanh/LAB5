/*
 * command_parser_fsm.c
 *
 *  Created on: Nov 18, 2026
 */

#include "command_parser_fsm.h"

static uint8_t read_index = 0;

void command_parser_fsm(void) {
	while (read_index != index_buffer) {
		uint8_t c = buffer[read_index++];
		if (read_index >= MAX_BUFFER_SIZE) {
			read_index = 0;
		}

		/* 1. Next-state transition function delta_1(parser_status, c) */
		switch (parser_status) {
		case PARSER_INIT:
		case PARSER_ACCEPT_RST:
		case PARSER_ACCEPT_OK:
		case PARSER_INVALID:
			if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '#' || c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_START:
			if (c == 'R') {
				parser_status = PARSER_GOT_R;
			} else if (c == 'O') {
				parser_status = PARSER_GOT_O;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '#' || c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_R:
			if (c == 'S') {
				parser_status = PARSER_GOT_RS;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '#' || c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_RS:
			if (c == 'T') {
				parser_status = PARSER_GOT_RST;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '#' || c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_RST:
			if (c == '#') {
				parser_status = PARSER_ACCEPT_RST;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_O:
			if (c == 'K') {
				parser_status = PARSER_GOT_OK;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '#' || c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		case PARSER_GOT_OK:
			if (c == '#') {
				parser_status = PARSER_ACCEPT_OK;
			} else if (c == '!') {
				parser_status = PARSER_GOT_START;
			} else if (c == '\r' || c == '\n') {
				parser_status = PARSER_INVALID;
			} else {
				parser_status = PARSER_INIT;
			}
			break;

		default:
			parser_status = PARSER_INIT;
			break;
		}

		/* 2. Moore output function lambda_1(parser_status) */
		switch (parser_status) {
		case PARSER_ACCEPT_RST:
			command_data = CMD_RST;
			command_flag = 1;
			break;

		case PARSER_ACCEPT_OK:
			command_data = CMD_OK;
			command_flag = 1;
			break;

		case PARSER_INVALID:
			command_data = CMD_NONE;
			command_flag = 1;
			break;

		default:
			break;
		}
	}
}
