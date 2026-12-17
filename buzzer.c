#include <xc.h>
#include "buzzer.h"

volatile unsigned int buzzer_count = 0;

void init_buzzer(void)
{
    BUZZER_DDR = 0;

    BUZZER = 0;
}

void buzzer_start(unsigned int duration)
{
    unsigned char gie = GIE;

    GIE = 0;

    buzzer_count = duration * 5;

    BUZZER = (buzzer_count != 0);

    GIE = gie;
}

void buzzer_update(void)
{
    if(buzzer_count > 0)
    {
        buzzer_count--;

        if(buzzer_count == 0)
        {
            BUZZER = 0;
        }
    }
}