// parser.h

#ifndef PARSER_H
#define PARSER_H

typedef enum { CMD_SERVO, CMD_RESET, CMD_GRIPPER_OPEN, CMD_GRIPPER_CLOSE }CommandKind;//With gripper we dont care about servo_number and angle

typedef enum { PARSE_OK, PARSE_ERR_EMPTY_LINE, PARSE_ERR_NULL, PARSE_ERR_WRONG_NUM, PARSE_ERR_WRONG_NUM_OF_ARG, PARSE_ERR_WRONG_ARG, PARSE_ERR_UNKNOWN_CMD }ParseCode;

// WRONG_NUM - stands for incorrect angle, WRONG_ARG stands for incorrect servo value, WRONG_NUM_OF_ARG stands for incorrect number of arguments,


typedef struct {
	CommandKind kind;//If kind == CMD_RESET we only read kind and servo number
	int servo_number;
	int angle;
}Command;

ParseCode parser_text_to_cmd(const char* line, Command* out);

#endif 

//parser.c

#include <stdio.h>
#include "parser.h"
#include "servo.h"
#include <stddef.h>
#include <string.h>

static int is_num_ok(int a) {

	return (a >= 0 && a < SERVO_COUNTER);
}

ParseCode parser_text_to_cmd(const char* line, Command* out) {
	char buffer[8] = { 0 };
	int a, b;
	char extra_char[2];

	if (line == NULL || out == NULL) {
		return PARSE_ERR_NULL;
	}
	int n = sscanf(line, "%7s %d %d %1s", buffer, &a, &b, extra_char);

	if (n == EOF) {
		return PARSE_ERR_EMPTY_LINE;
	}

	if (strcmp(buffer, "SERVO") == 0) {
		switch (n) {
		case(1):
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		case(2):
			return PARSE_ERR_WRONG_NUM;
		case(3):
			if (is_num_ok(a)) {
				break;
			}
			else {
				return PARSE_ERR_WRONG_ARG;
			}

		case(4)://now gripper
			return PARSE_ERR_WRONG_NUM_OF_ARG;


		case(5):
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		}


		out->kind = CMD_SERVO;
		out->servo_number = a;
		out->angle = b;
	}

	else if (strcmp(buffer, "RESET") == 0) {
		int k = sscanf(line, "%7s %d %1s", buffer, &a, extra_char);
		switch (k) {
		case(1):
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		case(2):
			if (is_num_ok(a)) {
				break;
			}
			else {
				return PARSE_ERR_WRONG_ARG;
			}
		case(3):
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		}
		
			out->kind = CMD_RESET;
			out->servo_number = a;
	}
	else if (strcmp(buffer, "OPEN") == 0) {
		if (sscanf(line, "%7s %1s", buffer, extra_char) != 1) {
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		}
		else {
			out->kind = CMD_GRIPPER_OPEN;
		}
	}
	else if (strcmp(buffer, "CLOSE") == 0) {
		if (sscanf(line, "%7s %1s", buffer, extra_char) != 1) {
			return PARSE_ERR_WRONG_NUM_OF_ARG;
		}
		else {
			out->kind = CMD_GRIPPER_CLOSE;
		}
	}
	else { return PARSE_ERR_UNKNOWN_CMD; }


	return PARSE_OK; //todo
}
