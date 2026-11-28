#include <stdio.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif // !M_PI

int main() {
	
	/* Length [m] */
	const double L_UPPER_ARM = 0.17;
	const double L_FOREARM = 0.15;
	const double L_GRIPPER = 0.08;   /* base assumption: gripper and load work at the end */

	/* Weights [kg] */
	const double M_UPPER_ARM = 0.30;
	const double M_FOREARM = 0.15;
	const double M_GRIPPER = 0.15;  /* with servo */
	const double M_SERVO_ELBOW = 0.08;  /* sits in elbow's joint */
	const double M_SERVO_WRIST = 0.08;  /* sits in wrists joint */
	const double M_LOAD = 0.30;

	/* Servos [kg*cm] - Catalog values according to the voltage */
	const double SERVO_SHOULDER_KGCM = 50.0;
	const double SERVO_ELBOW_KGCM = 25.0;


	
	double max_angle = M_PI / 2;

	double angle_in_rad;
	
	double additive = 10 * M_PI / 180;
	double shoulder_torque;
	for (angle_in_rad = 0; angle_in_rad <= max_angle; angle_in_rad += additive) {
		double deg = angle_in_rad * (180.0 / M_PI);//Sucb calculations give negligible torque errors but we account for them
		
		

		double gripper_torque = (M_GRIPPER + M_LOAD) * L_GRIPPER * sin(angle_in_rad) * 100.0;
		
		double elbow_torque = (M_FOREARM * (L_FOREARM / 2.0) + M_SERVO_WRIST * L_FOREARM+ (M_GRIPPER + M_LOAD) * L_FOREARM) * sin(angle_in_rad) * 100.0 + gripper_torque;
		
		double mass_beyond_elbow = M_FOREARM + M_SERVO_WRIST + M_GRIPPER + M_LOAD;
		shoulder_torque = (M_UPPER_ARM * (L_UPPER_ARM / 2.0)+ M_SERVO_ELBOW * L_UPPER_ARM + mass_beyond_elbow * L_UPPER_ARM) * sin(angle_in_rad) * 100.0 + elbow_torque;
		
		printf("Angle: %5.1f deg | Gripper Torque: %6.2f kg*cm | Elbow Torque: %6.2f kg*cm Margin %.2fx| Shoulder Torque: %6.2f kg*cm Margin %.2fx | \n", deg, gripper_torque,elbow_torque, SERVO_ELBOW_KGCM/elbow_torque,shoulder_torque,SERVO_SHOULDER_KGCM/shoulder_torque);//In first case division by 0 solution n/a
		
	}
	printf("Servo required for 1.7x margin: %.1f kg*cm at 90 deg\n", shoulder_torque * 1.7);//We focus on marginal value where sine is 90 deg

	return 0;
}

