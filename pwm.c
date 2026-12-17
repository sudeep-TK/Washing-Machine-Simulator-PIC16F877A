#include <xc.h>
#include "pwm.h"

void init_pwm(void)
{
    TRISC2 = 0;

    PR2 = 249;

    CCP1CON = 0x0C;

    CCPR1L = 0;

    // Timer2 prescaler 1:4
    T2CKPS0 = 1;
    T2CKPS1 = 0;

    TMR2 = 0;
    TMR2ON = 1;
}

void set_duty_cycle(unsigned char duty)
{
    unsigned int value;

    if(duty > 100)
    {
        duty = 100;
    }

    value = duty * 10;

    CCPR1L = value >> 2;

    CCP1CON = (CCP1CON & 0xCF)
              | ((value & 0x03) << 4);
}