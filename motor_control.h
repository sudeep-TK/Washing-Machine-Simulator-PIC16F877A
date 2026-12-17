#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <xc.h>

#define WATER_INLET RB3
#define WATER_DRAIN RB4

#define MOTOR_CW  RB5
#define MOTOR_CCW RB6

#define POWER_LED RB7

void init_motor_control(void);

void motor_clockwise(void);
void motor_anticlockwise(void);
void motor_stop(void);

void all_outputs_off(void);

#endif