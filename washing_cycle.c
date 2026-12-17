#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "pwm.h"
#include "timer0.h"
#include "washing_machine.h"
#include "washing_cycle.h"

typedef enum
{
    FILLING,
    WASHING,
    DRAINING,
    REFILLING,
    RINSING,
    FINAL_DRAIN,
    SPINNING,
    FINISHED

} Cycle_State;

static Cycle_State stage;

static unsigned char wash_mode;
static unsigned char remaining;
static unsigned char elapsed;

static unsigned char wash_speed;
static unsigned char rinse_speed;
static unsigned char spin_speed;

static unsigned int target;

static unsigned char paused;
static unsigned char active;


// Configure speed based on fabric
static void configure_speed(unsigned char fabric)
{
    switch(fabric)
    {
        case COTTON:
            wash_speed = 50;
            rinse_speed = 30;
            spin_speed = 90;
            break;

        case SILK:
            wash_speed = 25;
            rinse_speed = 20;
            spin_speed = 30;
            break;

        case WOOL:
            wash_speed = 30;
            rinse_speed = 20;
            spin_speed = 40;
            break;

        case JEANS:
            wash_speed = 70;
            rinse_speed = 50;
            spin_speed = 90;
            break;

        default:
            wash_speed = 45;
            rinse_speed = 30;
            spin_speed = 70;
            break;
    }
}


// Stop motor and valves, keep power LED ON
static void outputs_idle(void)
{
    set_duty_cycle(0);

    PORTB = 0x80;
}


// Control motor direction
static void rotate_motor(unsigned char speed)
{
    unsigned char position;

    position = elapsed % 8;

    if(position < 3)
    {
        PORTB = 0xA0;

        set_duty_cycle(speed);
    }
    else if(position >= 4 && position < 7)
    {
        PORTB = 0xC0;

        set_duty_cycle(speed);
    }
    else
    {
        outputs_idle();
    }
}


// Activate outputs according to current stage
static void apply_outputs(void)
{
    switch(stage)
    {
        case FILLING:
        case REFILLING:

            set_duty_cycle(0);

            PORTB = 0x88;
            break;

        case WASHING:

            rotate_motor(wash_speed);
            break;

        case DRAINING:
        case FINAL_DRAIN:

            set_duty_cycle(0);

            PORTB = 0x90;
            break;

        case RINSING:

            rotate_motor(rinse_speed);
            break;

        case SPINNING:

            PORTB = 0xA0;

            set_duty_cycle(spin_speed);
            break;

        case FINISHED:

            outputs_idle();
            break;
    }
}


// Display current operation
static void display_stage(void)
{
    clcd_clear();

    clcd_print("WASHING MACHINE", LINE1(0));

    switch(stage)
    {
        case FILLING:
            clcd_print("WATER FILLING", LINE2(0));
            break;

        case WASHING:
            clcd_print("WASHING...", LINE2(0));
            break;

        case DRAINING:
            clcd_print("DRAINING...", LINE2(0));
            break;

        case REFILLING:
            clcd_print("WATER REFILLING", LINE2(0));
            break;

        case RINSING:
            clcd_print("RINSING...", LINE2(0));
            break;

        case FINAL_DRAIN:
            clcd_print("FINAL DRAINING", LINE2(0));
            break;

        case SPINNING:
            clcd_print("SPINNING...", LINE2(0));
            break;

        case FINISHED:
            break;
    }

    clcd_print("TIME: 00:00", LINE3(0));

    display_time(remaining);

    clcd_print("5.PAUSE 6.STOP", LINE4(0));
}


// Change to next stage
static void next_stage(Cycle_State next)
{
    outputs_idle();

    stage = next;

    elapsed = 0;

    sec_flag = 0;

    if(stage != FINISHED)
    {
        apply_outputs();

        display_stage();
    }
}


// Start complete washing cycle
void start_cycle(unsigned char mode,
                 unsigned char fabric,
                 unsigned char water)
{
    wash_mode = mode;

    remaining = mode * 20 + 10;

    configure_speed(fabric);

    switch(water)
    {
        case WATER_LOW:
            target = 340;
            break;

        case WATER_MEDIUM:
            target = 700;
            break;

        default:
            target = 1000;
            break;
    }

    paused = 0;
    active = 1;

    next_stage(FILLING);
}


// Automatic washing cycle update
unsigned char update_cycle(void)
{
    if(active == 0 || paused == 1)
    {
        return 0;
    }

    // Water filling and refilling
    if(stage == FILLING || stage == REFILLING)
    {
        if(read_adc() >= target)
        {
            if(stage == FILLING)
            {
                next_stage(WASHING);
            }
            else
            {
                next_stage(RINSING);
            }
        }

        return 0;
    }

    // One-second timer event
    if(sec_flag == 1)
    {
        sec_flag = 0;

        elapsed++;

        if(remaining > 0)
        {
            remaining--;

            display_time(remaining);
        }

        switch(stage)
        {
            case WASHING:

                if(elapsed >= wash_mode * 10)
                {
                    next_stage(DRAINING);
                }
                else
                {
                    rotate_motor(wash_speed);
                }

                break;

            case DRAINING:

                if(elapsed >= 5)
                {
                    next_stage(REFILLING);
                }

                break;

            case RINSING:

                if(elapsed >= wash_mode * 5)
                {
                    next_stage(FINAL_DRAIN);
                }
                else
                {
                    rotate_motor(rinse_speed);
                }

                break;

            case FINAL_DRAIN:

                if(elapsed >= 5)
                {
                    next_stage(SPINNING);
                }

                break;

            case SPINNING:

                if(elapsed >= wash_mode * 5)
                {
                    next_stage(FINISHED);

                    active = 0;

                    return 1;
                }

                break;

            default:
                break;
        }
    }

    return 0;
}


// Pause washing machine
void pause_cycle(void)
{
    paused = 1;

    outputs_idle();

    display_paused(remaining);
}


// Resume from same stage
void resume_cycle(void)
{
    paused = 0;

    sec_flag = 0;

    apply_outputs();

    display_stage();
}


// Stop complete washing cycle
void stop_cycle(void)
{
    active = 0;
    paused = 0;

    outputs_idle();

    sec_flag = 0;
}