//servo.h

#ifndef SERVO_H
#define SERVO_H


enum { SERVO_OK, SERVO_ERR_RANGE, SERVO_ERR_CONFIG, SERVO_ERR_NULL};
typedef enum { SERVO_BASE, SERVO_SHOULDER, SERVO_ELBOW, SERVO_WRIST,SERVO_GRIPPER, SERVO_COUNTER }ServoType;
typedef enum { GRIPPER_OPEN, GRIPPER_CLOSE }GripperAction; // TODO zaimplementowac grippera
typedef enum { SERVO_IDLE, SERVO_MOVING, SERVO_ERROR } ServoState;

typedef struct{
	int max_angle;
	int min_angle;
	int current_angle;
	
	int min_impulse;
	int max_impulse;
	
	int target_angle;
	ServoState state;

}Servo;

int servo_angle_to_impulse(const Servo* s, int angle, int* impulse);

#endif

//servo.c

#include "servo.h"
#include <stddef.h>

int servo_angle_to_impulse(const Servo* s, int angle, int* impulse) {
	if (s == NULL || impulse == NULL) {
		return SERVO_ERR_NULL;
	}
	if (s->max_angle == s->min_angle) {
		return SERVO_ERR_CONFIG;
	}
	if (angle > s->max_angle || angle < s->min_angle) {
		return SERVO_ERR_RANGE;
	}
	
	*impulse = s->min_impulse + ((angle - s->min_angle) * (s->max_impulse - s->min_impulse)) / (s->max_angle - s->min_angle);

	return SERVO_OK;
}
