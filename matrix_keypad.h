#ifndef MATRIX_KEYPAD_H
#define MATRIX_KEYPAD_H

#include <xc.h>

#define ROW1 RD3
#define ROW2 RD2
#define ROW3 RD1
#define ROW4 RD0

#define COL1 RB0
#define COL2 RB1
#define COL3 RB2

#define STATE 1
#define LEVEL 0

#define ALL_RELEASED 0xFF

void init_matrix_keypad(void);

unsigned char read_matrix_keypad(unsigned char mode);

#endif