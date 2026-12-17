#include <xc.h>
#include "matrix_keypad.h"

#define _XTAL_FREQ 20000000


void init_matrix_keypad(void)
{
    TRISB |= 0x07;
    TRISD &= 0xF0;

    nRBPU = 0;

    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 1;
}

static unsigned char scan_keypad(void)
{
    unsigned char key = ALL_RELEASED;

    // First row
    ROW1 = 0;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 1;

    __delay_us(10);

    if(COL1 == 0) key = 1;
    else if(COL2 == 0) key = 2;
    else if(COL3 == 0) key = 3;

    // Second row
    ROW1 = 1;
    ROW2 = 0;
    ROW3 = 1;
    ROW4 = 1;

    __delay_us(10);

    if(COL1 == 0) key = 4;
    else if(COL2 == 0) key = 5;
    else if(COL3 == 0) key = 6;

    // Third row
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 0;
    ROW4 = 1;

    __delay_us(10);

    if(COL1 == 0) key = 7;
    else if(COL2 == 0) key = 8;
    else if(COL3 == 0) key = 9;

    // Fourth row
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 0;

    __delay_us(10);

    if(COL1 == 0) key = '*';
    else if(COL2 == 0) key = 0;
    else if(COL3 == 0) key = '#';

    // Restore all rows
    ROW1 = 1;
    ROW2 = 1;
    ROW3 = 1;
    ROW4 = 1;

    return key;
}

unsigned char read_matrix_keypad(unsigned char mode)
{
    static unsigned char once = 1;

    unsigned char key = scan_keypad();

    if(mode == LEVEL)
    {
        return key;
    }

    if(key == ALL_RELEASED)
    {
        once = 1;
    }
    else if(once == 1)
    {
        once = 0;
        return key;
    }

    return ALL_RELEASED;
}