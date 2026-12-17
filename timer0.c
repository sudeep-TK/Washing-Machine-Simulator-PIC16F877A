#include <xc.h>
#include "timer0.h"
#include "buzzer.h"

volatile unsigned char sec_flag = 0;

void init_timer0(void)
{
    T0CS = 0;

    PSA = 0;

    PS2 = 0;
    PS1 = 0;
    PS0 = 1;

    TMR0 = 6;

    TMR0IF = 0;
    TMR0IE = 1;

    GIE = 1;
}

void __interrupt() isr(void)
{
    static unsigned int count = 0;

    if(TMR0IF == 1)
    {
        TMR0 += 6;

        TMR0IF = 0;

        buzzer_update();

        if(++count == 5000)
        {
            count = 0;
            sec_flag = 1;
        }
    }
}