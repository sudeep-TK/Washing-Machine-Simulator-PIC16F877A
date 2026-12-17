#include <xc.h>
#include "clcd.h"
#include "washing_machine.h"

void display_power_off(void)
{
    clcd_clear();

    clcd_print("WASHING MACHINE", LINE1(0));
    clcd_print("   POWER OFF", LINE2(0));
    clcd_print("PRESS 0 FOR ON", LINE4(0));
}

void display_power_on(void)
{
    clcd_clear();

    clcd_print("   AUTOMATIC", LINE1(0));
    clcd_print("WASHING MACHINE", LINE2(0));
    clcd_print("  POWERING ON", LINE3(0));
    clcd_print(" PLEASE WAIT...", LINE4(0));
}

void display_menu(void)
{
    clcd_clear();

    clcd_print("SELECT WASH MODE", LINE1(0));
    clcd_print("1. QUICK WASH", LINE2(0));
    clcd_print("2. NORMAL WASH", LINE3(0));
    clcd_print("3. HEAVY WASH", LINE4(0));
}

void display_selected_mode(unsigned char mode)
{
    clcd_clear();

    clcd_print("SELECTED MODE", LINE1(0));

    switch(mode)
    {
        case QUICK_WASH:
            clcd_print("QUICK WASH", LINE2(0));
            clcd_print("TIME: 00:30", LINE3(0));
            break;

        case NORMAL_WASH:
            clcd_print("NORMAL WASH", LINE2(0));
            clcd_print("TIME: 00:50", LINE3(0));
            break;

        case HEAVY_WASH:
            clcd_print("HEAVY WASH", LINE2(0));
            clcd_print("TIME: 01:10", LINE3(0));
            break;
    }

    clcd_print("#.NEXT  *.BACK", LINE4(0));
}

void display_fabric_menu(void)
{
    clcd_clear();

    clcd_print("SELECT FABRIC", LINE1(0));
    clcd_print("1.COTTON 2.SILK", LINE2(0));
    clcd_print("3.WOOL  4.JEANS", LINE3(0));
    clcd_print("5.MIXED  *.BACK", LINE4(0));
}

void display_selected_fabric(unsigned char fabric)
{
    clcd_clear();

    clcd_print("SELECTED FABRIC", LINE1(0));

    switch(fabric)
    {
        case COTTON:
            clcd_print("COTTON", LINE2(0));
            break;

        case SILK:
            clcd_print("SILK", LINE2(0));
            break;

        case WOOL:
            clcd_print("WOOL", LINE2(0));
            break;

        case JEANS:
            clcd_print("JEANS", LINE2(0));
            break;

        case MIXED:
            clcd_print("MIXED CLOTHES", LINE2(0));
            break;
    }

    clcd_print("FABRIC SELECTED", LINE3(0));
    clcd_print("#.NEXT  *.BACK", LINE4(0));
}

void display_water_menu(void)
{
    clcd_clear();

    clcd_print("SET WATER LEVEL", LINE1(0));
    clcd_print("1. LOW", LINE2(0));
    clcd_print("2. MEDIUM", LINE3(0));
    clcd_print("3.HIGH  *.BACK", LINE4(0));
}

void display_selected_water(unsigned char water)
{
    clcd_clear();

    clcd_print("SELECTED WATER", LINE1(0));

    switch(water)
    {
        case WATER_LOW:
            clcd_print("LOW LEVEL", LINE2(0));
            break;

        case WATER_MEDIUM:
            clcd_print("MEDIUM LEVEL", LINE2(0));
            break;

        case WATER_HIGH:
            clcd_print("HIGH LEVEL", LINE2(0));
            break;
    }

    clcd_print("WATER LEVEL SET", LINE3(0));
    clcd_print("#.NEXT  *.BACK", LINE4(0));
}

void display_summary(unsigned char mode,
                     unsigned char fabric,
                     unsigned char water)
{
    clcd_clear();

    clcd_print("MODE: ", LINE1(0));

    switch(mode)
    {
        case QUICK_WASH:
            clcd_print("QUICK", LINE1(6));
            break;

        case NORMAL_WASH:
            clcd_print("NORMAL", LINE1(6));
            break;

        case HEAVY_WASH:
            clcd_print("HEAVY", LINE1(6));
            break;
    }

    clcd_print("FABRIC: ", LINE2(0));

    switch(fabric)
    {
        case COTTON:
            clcd_print("COTTON", LINE2(8));
            break;

        case SILK:
            clcd_print("SILK", LINE2(8));
            break;

        case WOOL:
            clcd_print("WOOL", LINE2(8));
            break;

        case JEANS:
            clcd_print("JEANS", LINE2(8));
            break;

        case MIXED:
            clcd_print("MIXED", LINE2(8));
            break;
    }

    clcd_print("WATER: ", LINE3(0));

    switch(water)
    {
        case WATER_LOW:
            clcd_print("LOW", LINE3(7));
            break;

        case WATER_MEDIUM:
            clcd_print("MEDIUM", LINE3(7));
            break;

        case WATER_HIGH:
            clcd_print("HIGH", LINE3(7));
            break;
    }

    switch(mode)
    {
        case QUICK_WASH:
            clcd_print("00:30 #NEXT *BK", LINE4(0));
            break;

        case NORMAL_WASH:
            clcd_print("00:50 #NEXT *BK", LINE4(0));
            break;

        case HEAVY_WASH:
            clcd_print("01:10 #NEXT *BK", LINE4(0));
            break;
    }
}
void display_ready(void)
{
    clcd_clear();

    clcd_print(" READY TO WASH", LINE1(0));
    clcd_print("4. START", LINE2(0));
    clcd_print("5. PAUSE/RESUME", LINE3(0));
    clcd_print("6.STOP  *.BACK", LINE4(0));
}

void display_time(unsigned char time)
{
    unsigned char min;
    unsigned char sec;

    min = time / 60;
    sec = time % 60;

    clcd_putch(min / 10 + '0', LINE3(6));
    clcd_putch(min % 10 + '0', LINE3(7));

    clcd_putch(':', LINE3(8));

    clcd_putch(sec / 10 + '0', LINE3(9));
    clcd_putch(sec % 10 + '0', LINE3(10));
}

void display_running(unsigned char time)
{
    clcd_clear();

    clcd_print("WASHING MACHINE", LINE1(0));
    clcd_print("STATUS: RUNNING", LINE2(0));
    clcd_print("TIME: 00:00", LINE3(0));
    clcd_print("5.PAUSE 6.STOP", LINE4(0));

    display_time(time);
}

void display_paused(unsigned char time)
{
    clcd_clear();

    clcd_print("WASHING MACHINE", LINE1(0));
    clcd_print("STATUS: PAUSED", LINE2(0));
    clcd_print("TIME: 00:00", LINE3(0));
    clcd_print("5.RESUME 6.STOP", LINE4(0));

    display_time(time);
}

void display_completed(void)
{
    clcd_clear();

    clcd_print(" WASH COMPLETED", LINE1(0));
    clcd_print(" REMOVE CLOTHES", LINE2(0));
    clcd_print("   THANK YOU!", LINE3(0));
    clcd_print("6. MAIN MENU", LINE4(0));
}