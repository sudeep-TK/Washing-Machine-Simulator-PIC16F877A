#include <xc.h>
#include "adc.h"

#define _XTAL_FREQ 20000000

void init_adc(void)
{
    TRISA0 = 1;

    ADCON0 = 0x81;

    ADCON1 = 0x8E;
}

unsigned int read_adc(void)
{
    __delay_us(25);

    GO_nDONE = 1;

    while(GO_nDONE);

    return ((unsigned int)ADRESH << 8) | ADRESL;
}