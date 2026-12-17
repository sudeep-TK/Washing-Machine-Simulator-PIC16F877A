#include <xc.h>
#include "motor_control.h"
#include "pwm.h"

void init_motor_control(void)
{
    TRISB = 0x07;

    all_outputs_off();
}

void motor_clockwise(void)
{
    MOTOR_CCW = 0;
    MOTOR_CW = 1;
}

void motor_anticlockwise(void)
{
    MOTOR_CW = 0;
    MOTOR_CCW = 1;
}

void motor_stop(void)
{
    MOTOR_CW = 0;
    MOTOR_CCW = 0;

    set_duty_cycle(0);
}

void all_outputs_off(void)
{
    WATER_INLET = 0;
    WATER_DRAIN = 0;

    motor_stop();

    POWER_LED = 0;
}