#include <xc.h>
#include "clcd.h"

void clcd_write(unsigned char data, unsigned char mode)
{
    CLCD_RS = mode;

    CLCD_DATA_PORT = data;

    CLCD_EN = HI;

    __delay_us(100);

    CLCD_EN = LOW;

    __delay_us(4100);
}

void init_clcd(void)
{
    CLCD_DATA_PORT_DDR = 0x00;

    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;

    CLCD_EN = LOW;

    __delay_ms(30);

    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND);

    clcd_write(TWO_LINES_5x8_8_BIT_MODE,
               INSTRUCTION_COMMAND);

    clcd_write(CLEAR_DISP_SCREEN,
               INSTRUCTION_COMMAND);

    clcd_write(DISP_ON_AND_CURSOR_OFF,
               INSTRUCTION_COMMAND);

    clcd_write(ENTRY_MODE,
               INSTRUCTION_COMMAND);
}

void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND);
    clcd_write(data, DATA_COMMAND);
}

void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INSTRUCTION_COMMAND);

    while(*str != '\0')
    {
        clcd_write(*str, DATA_COMMAND);
        str++;
    }
}

void clcd_clear(void)
{
    clcd_write(CLEAR_DISP_SCREEN,
               INSTRUCTION_COMMAND);
}