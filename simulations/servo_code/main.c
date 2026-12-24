#include <stdio.h>
#include "servo.h"
#include "arm.h"
#include "parser.h"
//additionally main tests every part of code with our  expected value
static void test_event(const char *name,ServoState start,ArmEvent ev, ServoState expected_state, ArmCode expected_code){
	
	Arm arm = { .state = start };
	ArmCode code = arm_handle_event(&arm, ev);

	if (code != expected_code) {
		printf("FAIL %s: code %d, expected %d\n", name, code, expected_code);
	}
	else if (arm.state != expected_state) {
		printf("FAIL %s: state %d, expected %d\n", name, arm.state, expected_state);
	}
	else {
		printf("PASS %s\n", name);
	}
}

static void test_parse(const char* line, ParseCode expected_code,CommandKind expected_kind,int expected_servo, int expected_angle)
{
	Command out = { .kind = CMD_RESET, .servo_number = 77, .angle = 77 };
	const char* shown = line ? line : "(null)";
	ParseCode code = parser_text_to_cmd(line, &out);
	if (code != expected_code) {
		printf("FAIL %s: code %d, expected %d\n", shown, code, expected_code);
	}
	else if (expected_code == PARSE_OK) {

		if (out.kind != expected_kind) {
			printf("FAIL kind %s: num %d, expected %d \n", shown, out.kind, expected_kind);
		}
		else if (out.servo_number != expected_servo) {
			printf("FAIL servo %s: num %d, expected %d \n", shown, out.servo_number, expected_servo);
		}
		else if (out.angle != expected_angle) {
			printf("FAIL angle %s: num %d, expected %d \n", shown, out.angle, expected_angle);
		}
		else {
			printf("PASS %s\n", shown);
			
		}
	}
	else {
		if (out.kind != CMD_RESET || out.servo_number != 77 || out.angle != 77) {
			printf("FAIL %s: out modified on error!\n", shown);
		}
		else {
			printf("PASS %s\n", shown);
		
			return PARSE_OK;
		}
	}
}

static void test_move(const char* name, ServoState start, int target_before,int angle, ArmCode expected_code,ServoState expected_state, int expected_target)
{

	Arm arm = {
		.state = start,
		.servo = { .min_angle = 20, .max_angle = 160,
				   .min_impulse = 500, .max_impulse = 2500 },
		.target_angle = target_before
	};

	ArmCode code = arm_move_to(&arm, angle);

	if (code != expected_code) {
		printf("FAIL %s: code %d, expected %d\n", name, code, expected_code);
	}
	else if (arm.state != expected_state) {
		printf("FAIL %s: state %d, expected %d\n", name, arm.state, expected_state);
	}
	else if (arm.target_angle != expected_target) {
		printf("FAIL %s: target %d, expected %d\n", name, arm.target_angle, expected_target);
	}
	else {
		printf("PASS %s\n", name);
	}
}

static void test(const char *name,const Servo *s,int angle,int expected_code,int expected_impulse) 
{
	int impulse = 0;
	int code = servo_angle_to_impulse(s, angle, &impulse);
	if (code != expected_code) {
		printf("FAIL %s: code %d, expected %d\n", name, code, expected_code);
	}
	else if (code == SERVO_OK && impulse != expected_impulse) {
		printf("FAIL %s: impuls %d, expected %d\n", name, impulse, expected_impulse);
	}
	else {
		printf("PASS %s\n", name);
	}
}

int main(void) {
	Servo shoulder = { .min_angle = 20, .max_angle = 160, .current_angle = 90,
				   .min_impulse = 500, .max_impulse = 2500 };
	Servo wrist = { .min_angle = 0,  .max_angle = 180, .current_angle = 90,
					   .min_impulse = 500, .max_impulse = 2500 };
	Servo elbow = { .min_angle = 20,  .max_angle = 20, .current_angle = 90,
					   .min_impulse = 500, .max_impulse = 2500 };

	test("wrist 90", &wrist, 90, SERVO_OK, 1500);
	test("wrist 181", &wrist, 181, SERVO_ERR_RANGE, 0);
	test("wrist 0", &wrist, 0, SERVO_OK, 500);
	test("wrist 45", &wrist, 45, SERVO_OK, 1000);
	test("wrist -1", &wrist, -1, SERVO_ERR_RANGE, 0);
	test("wrist 180", &wrist, 180, SERVO_OK, 2500);
	test("wrist 1 (truncation)", &wrist, 1, SERVO_OK, 511);

	test("shoulder 20", &shoulder, 20, SERVO_OK, 500);
	test("shoulder 160", &shoulder, 160, SERVO_OK, 2500);
	test("shoulder 19", &shoulder, 19, SERVO_ERR_RANGE, 0);
	test("shoulder 161", &shoulder, 161, SERVO_ERR_RANGE, 0);

	test("null servo", NULL, 90, SERVO_ERR_NULL, 0);
	test("bad config min==max", &elbow, 90, SERVO_ERR_CONFIG, 0);

	test_event("idle + move_cmd", ARM_IDLE, EV_MOVE_CMD, ARM_MOVING, ARM_OK);
	test_event("idle + move_done", ARM_IDLE, EV_MOVE_DONE, ARM_IDLE, ARM_ERR_STATE);
	test_event("idle + fault", ARM_IDLE, EV_FAULT, ARM_ERROR, ARM_OK);
	test_event("idle + reset", ARM_IDLE, EV_RESET, ARM_IDLE, ARM_OK);

	test_event("moving + move_cmd", ARM_MOVING, EV_MOVE_CMD, ARM_MOVING, ARM_ERR_BUSY);
	test_event("moving + move_done", ARM_MOVING, EV_MOVE_DONE, ARM_IDLE, ARM_OK);
	test_event("moving + fault", ARM_MOVING, EV_FAULT, ARM_ERROR, ARM_OK);
	test_event("moving + reset", ARM_MOVING, EV_RESET, ARM_MOVING, ARM_ERR_BUSY);

	test_event("error + move_cmd", ARM_ERROR, EV_MOVE_CMD, ARM_ERROR, ARM_ERR_FORBIDDEN);
	test_event("error + move_done", ARM_ERROR, EV_MOVE_DONE, ARM_ERROR, ARM_ERR_FORBIDDEN);
	test_event("error + fault", ARM_ERROR, EV_FAULT, ARM_ERROR, ARM_OK);
	test_event("error + reset", ARM_ERROR, EV_RESET, ARM_IDLE, ARM_OK);

	test_move("idle + valid angle", ARM_IDLE, 30, 90, ARM_OK, ARM_MOVING, 90);
	test_move("idle + out of range", ARM_IDLE, 50, 170, ARM_ERR_RANGE, ARM_IDLE, 50);
	test_move("moving + move_to", ARM_MOVING, 60, 100, ARM_ERR_BUSY, ARM_MOVING, 60);
	test_move("error + move_to", ARM_ERROR, 60, 100, ARM_ERR_FORBIDDEN, ARM_ERROR, 60);

	ArmCode null_code = arm_move_to(NULL, 90);
	if (null_code != ARM_ERR_NULL) {
		printf("FAIL move_to NULL: code %d, expected %d\n", null_code, ARM_ERR_NULL);
	}
	else {
		printf("PASS move_to NULL\n");
	}
	// 1. Sekwencja zmiany current_angle po zakończeniu ruchu
	Arm seq_arm = {
		.state = ARM_IDLE,
		.servo = { .min_angle = 20, .max_angle = 160, .current_angle = 90,
				   .min_impulse = 500, .max_impulse = 2500 },
		.target_angle = 90
	};
	ArmCode seq_code = arm_move_to(&seq_arm, 120);
	if (seq_code != ARM_OK) {
		printf("FAIL seq current_angle (move_to): code %d, expected %d\n", seq_code, ARM_OK);
	}
	else if (seq_arm.state != ARM_MOVING) {
		printf("FAIL seq current_angle (move_to): state %d, expected %d\n", seq_arm.state, ARM_MOVING);
	}
	else if (seq_arm.target_angle != 120) {
		printf("FAIL seq current_angle (move_to): target %d, expected 120\n", seq_arm.target_angle);
	}
	else if (seq_arm.servo.current_angle != 90) {
		printf("FAIL seq current_angle: current_angle changed prematurely to %d\n", seq_arm.servo.current_angle);
	}
	else {
		seq_code = arm_handle_event(&seq_arm, EV_MOVE_DONE);
		if (seq_code != ARM_OK) {
			printf("FAIL seq current_angle (move_done): code %d, expected %d\n", seq_code, ARM_OK);
		}
		else if (seq_arm.servo.current_angle != 120) {
			printf("FAIL seq current_angle: got %d, expected 120\n", seq_arm.servo.current_angle);
		}
		else if (seq_arm.state != ARM_IDLE) {
			printf("FAIL seq current_angle: state %d, expected %d\n", seq_arm.state, ARM_IDLE);
		}
		else {
			printf("PASS seq current_angle\n");
		}
	}

	// 2. arm_handle_event z NULL
	ArmCode ev_null_code = arm_handle_event(NULL, EV_RESET);
	if (ev_null_code != ARM_ERR_NULL) {
		printf("FAIL handle_event NULL: code %d, expected %d\n", ev_null_code, ARM_ERR_NULL);
	}
	else {
		printf("PASS handle_event NULL\n");
	}

	// 3. Zła konfiguracja serwa (min_angle == max_angle) w arm_move_to
	Arm bad_cfg_arm = {
		.state = ARM_IDLE,
		.servo = { .min_angle = 20, .max_angle = 20, .current_angle = 20,
				   .min_impulse = 500, .max_impulse = 2500 },
		.target_angle = 20
	};
	ArmCode cfg_code = arm_move_to(&bad_cfg_arm, 90);
	if (cfg_code != ARM_ERR_CONFIG) {
		printf("FAIL move_to bad config: code %d, expected %d\n", cfg_code, ARM_ERR_CONFIG);
	}
	else if (bad_cfg_arm.state != ARM_IDLE) {
		printf("FAIL move_to bad config: state %d, expected %d\n", bad_cfg_arm.state, ARM_IDLE);
	}
	else if (bad_cfg_arm.target_angle != 20) {
		printf("FAIL move_to bad config: target changed to %d, expected 20\n", bad_cfg_arm.target_angle);
	}
	else {
		printf("PASS move_to bad config\n");
	}

	// 4. Granice zakresu dla arm_move_to
	test_move("move_to min boundary (20)", ARM_IDLE, 50, 20, ARM_OK, ARM_MOVING, 20);
	test_move("move_to max boundary (160)", ARM_IDLE, 50, 160, ARM_OK, ARM_MOVING, 160);
	test_move("move_to below min (19)", ARM_IDLE, 50, 19, ARM_ERR_RANGE, ARM_IDLE, 50);
	test_move("move_to above max (161)", ARM_IDLE, 50, 161, ARM_ERR_RANGE, ARM_IDLE, 50);

	
	test_parse("SERVO 1 90", PARSE_OK, CMD_SERVO, 1, 90);
	test_parse("RESET", PARSE_OK, CMD_RESET, 0, 0);
	test_parse("SERVO 1 -5", PARSE_OK, CMD_SERVO, 1, -5);
	test_parse("SERVO 1 90\n", PARSE_OK, CMD_SERVO, 1, 90);
	test_parse("  SERVO 1 90  ", PARSE_OK, CMD_SERVO, 1, 90);

	
	test_parse("SERVO 0 90", PARSE_OK, CMD_SERVO, 0, 90);
	test_parse("SERVO 3 90", PARSE_OK, CMD_SERVO, 3, 90);
	test_parse("SERVO -1 90", PARSE_ERR_WRONG_ARG, CMD_RESET, 0, 0);
	test_parse("SERVO 4 90", PARSE_ERR_WRONG_ARG, CMD_RESET, 0, 0);
	test_parse("SERVO 9 90", PARSE_ERR_WRONG_ARG, CMD_RESET, 0, 0);

	
	test_parse(NULL, PARSE_ERR_NULL, CMD_RESET, 0, 0);
	test_parse("", PARSE_ERR_EMPTY_LINE, CMD_RESET, 0, 0);
	test_parse("   ", PARSE_ERR_EMPTY_LINE, CMD_RESET, 0, 0);

	
	test_parse("servo 1 90", PARSE_ERR_UNKNOWN_CMD, CMD_RESET, 0, 0);
	test_parse("FOO", PARSE_ERR_UNKNOWN_CMD, CMD_RESET, 0, 0);
	test_parse("SERVO 1", PARSE_ERR_WRONG_NUM, CMD_RESET, 0, 0);
	test_parse("SERVO a 90", PARSE_ERR_WRONG_NUM_OF_ARG, CMD_RESET, 0, 0);
	test_parse("SERVO 1 9x", PARSE_ERR_WRONG_NUM_OF_ARG, CMD_RESET, 0, 0);
	test_parse("SERVO 1 90 abc", PARSE_ERR_WRONG_NUM_OF_ARG, CMD_RESET, 0, 0);
	test_parse("RESET 5", PARSE_ERR_WRONG_NUM_OF_ARG, CMD_RESET, 0, 0);

	/* Dodatkowy test spoza helpera: out == NULL */
	ParseCode out_null_code = parse_command("SERVO 1 90", NULL);
	if (out_null_code != PARSE_ERR_NULL) {
		printf("FAIL parse out NULL: code %d, expected %d\n", out_null_code, PARSE_ERR_NULL);
	}
	else {
		printf("PASS parse out NULL\n");
	}


	return 0;
}
