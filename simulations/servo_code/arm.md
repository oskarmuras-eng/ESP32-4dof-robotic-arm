## Arm.h

#ifndef ARM_H
#define ARM_H
#include "servo.h"



typedef enum { EV_MOVE_CMD, EV_MOVE_DONE, EV_FAULT, EV_RESET } ArmEvent;

typedef enum {ARM_OK, ARM_ERR_STATE, ARM_ERR_BUSY, ARM_ERR_FORBIDDEN, ARM_ERR_NULL, ARM_ERR_RANGE, ARM_ERR_CONFIG, ARM_ERR_SERVO_NUM,ARM_ERR_GRIPPER_ACTION
} ArmCode;

typedef struct {
	Servo servos[SERVO_COUNTER];
	

} Arm;

ArmCode arm_handle_event(Arm* arm,int servo, ArmEvent ev);
ArmCode arm_move_to(Arm* arm,int servo, int angle);
ArmCode arm_gripper(Arm* arm,GripperAction action );

#endif

## Arm.c

#include "servo.h"
#include "arm.h"
#include <stddef.h>

/*ARM_IDLE   + EV_MOVE_CMD  -> ARM_MOVING + ARM_OK
ARM_IDLE   + EV_MOVE_DONE -> ARM_IDLE + ARM_ERR_STATE
ARM_IDLE   + EV_FAULT     -> ARM_ERROR + ARM_OK
ARM_IDLE   + EV_RESET     -> ARM_IDLE + ARM_OK

ARM_MOVING + EV_MOVE_CMD  -> ARM_MOVING + ARM_ERR_BUSY
ARM_MOVING   + EV_MOVE_DONE -> ARM_IDLE + ARM_OK
ARM_MOVING   + EV_FAULT     -> ARM_ERROR + ARM_OK
ARM_MOVING   + EV_RESET  -> ARM_MOVING + ARM_ERR_BUSY

ARM_ERROR  + EV_MOVE_CMD    -> ARM_ERROR + ARM_ERR_FORBIDDEN
ARM_ERROR  + EV_MOVE_DONE -> ARM_ERROR + ARM_ERR_FORBIDDEN
ARM_ERROR   + EV_FAULT     -> ARM_ERROR + ARM_OK
ARM_ERROR   + EV_RESET  -> ARM_IDLE + ARM_OK */

static const int open_angle_const = 90;
static const int close_angle_const = 0;

ArmCode arm_handle_event(Arm* arm, int servo, ArmEvent ev) {
	if (arm == NULL) {
		return ARM_ERR_NULL;
	}
    if (servo < 0 || servo >= SERVO_COUNTER) {
        return ARM_ERR_SERVO_NUM;
    }
    
    
    if (ev == EV_FAULT) {
        for (int i = 0; i < SERVO_COUNTER; i++) {
            arm->servos[i].state = SERVO_ERROR;
        }
        return ARM_OK;
    }
    Servo* s = &arm->servos[servo];
	switch (s->state) {

        case SERVO_IDLE:
        
            switch (ev) {
        
            case EV_MOVE_CMD:
                for (int j = 0;j < SERVO_COUNTER; j++) {
                    if (arm->servos[j].state == SERVO_ERROR) {
                        return ARM_ERR_FORBIDDEN;
                    }
                }
                s->state = SERVO_MOVING;
                return ARM_OK;
        
            case EV_MOVE_DONE:
                s->state = SERVO_IDLE;
                return ARM_ERR_STATE;
        
            case EV_RESET:
                
                return ARM_OK;
            }
            break;

        case SERVO_MOVING:
            switch (ev) {

            case EV_MOVE_CMD:
                
                return ARM_ERR_BUSY;

            case EV_MOVE_DONE:
                s->current_angle = s->target_angle;
                s->state = SERVO_IDLE;
                return ARM_OK;

            case EV_RESET:
                return ARM_ERR_BUSY;
            }
        
            break;

        case SERVO_ERROR:
            switch (ev) {

            case EV_MOVE_CMD:
                return ARM_ERR_FORBIDDEN;

            case EV_MOVE_DONE:
                return ARM_ERR_FORBIDDEN;

            case EV_RESET:
                s->state = SERVO_IDLE;
                return ARM_OK;
            }
            break;
    }

    return ARM_ERR_STATE; 
}
ArmCode arm_move_to(Arm* arm, int servo, int angle) {
    if (arm == NULL) {
        return ARM_ERR_NULL;
    }
    if (servo < 0 || servo >= SERVO_COUNTER) {
        return ARM_ERR_SERVO_NUM;
    }
    int impulse;
    int servo_code = servo_angle_to_impulse(&arm->servos[servo],angle,&impulse);
   
    if (servo_code == SERVO_ERR_RANGE)  
        return ARM_ERR_RANGE;
    if (servo_code != SERVO_OK)         
        return ARM_ERR_CONFIG;
    ArmCode arm_move_code = arm_handle_event(arm,servo, EV_MOVE_CMD);
    if (arm_move_code != ARM_OK)
        return arm_move_code;

    arm->servos[servo].target_angle = angle;
    return ARM_OK;
}
ArmCode arm_gripper(Arm* arm, GripperAction action) {
    if (arm == NULL) {
        return ARM_ERR_NULL;
    }
    int angle;
    switch (action) {
    case(GRIPPER_OPEN):
        angle = open_angle_const;
        break;
    case(GRIPPER_CLOSE):
        angle = close_angle_const;
        break;
    default:
        return ARM_ERR_GRIPPER_ACTION;
    }
    

    return arm_move_to(arm, SERVO_GRIPPER, angle);
}
