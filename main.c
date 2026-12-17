#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"
#include "timer0.h"
#include "buzzer.h"
#include "washing_machine.h"
#include "adc.h"
#include "pwm.h"
#include "motor_control.h"
#include "washing_cycle.h"

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config LVP = OFF

typedef enum
{
    POWER_OFF,
    POWERING_ON,
    MENU,
    MODE_SELECTED,
    FABRIC_MENU,
    FABRIC_SELECTED,
    WATER_MENU,
    WATER_SELECTED,
    SUMMARY,
    READY,
    RUNNING,
    PAUSED,
    COMPLETED

} State;

void main(void)
{
    unsigned char key;
    unsigned char time = 0;
    unsigned char mode = 0;
    unsigned char fabric = 0;
    unsigned char water = 0;

    State state = POWER_OFF;

    TRISE = 0x00;
    PORTE = 0x00;

    // Initialize all peripherals
    init_adc();
    init_clcd();
    init_matrix_keypad();
    init_pwm();
    init_motor_control();
    init_buzzer();
    init_timer0();

    display_power_off();

    while(1)
    {
        key = read_matrix_keypad(STATE);

        // Power ON and OFF
        if(key == POWER_KEY)
        {
            if(state == POWER_OFF)
            {
                state = POWERING_ON;

                PORTB = 0x80;

                time = 0;
                sec_flag = 0;

                buzzer_start(500);

                display_power_on();
            }
            else
            {
                stop_cycle();

                all_outputs_off();

                state = POWER_OFF;

                mode = 0;
                fabric = 0;
                water = 0;
                time = 0;

                buzzer_start(500);

                display_power_off();
            }

            continue;
        }

        switch(state)
        {
            // Power OFF state
            case POWER_OFF:

                break;


            // Power ON welcome screen
            case POWERING_ON:

                if(sec_flag == 1)
                {
                    sec_flag = 0;

                    time++;

                    if(time >= 2)
                    {
                        state = MENU;

                        display_menu();
                    }
                }

                break;


            // Wash mode selection
            case MENU:

                if(key >= 1 && key <= 3)
                {
                    mode = key;

                    buzzer_start(100);

                    state = MODE_SELECTED;

                    display_selected_mode(mode);
                }

                break;


            // Confirm wash mode
            case MODE_SELECTED:

                if(key == BACK_KEY)
                {
                    state = MENU;

                    buzzer_start(100);

                    display_menu();
                }
                else if(key == CONFIRM_KEY)
                {
                    state = FABRIC_MENU;

                    buzzer_start(100);

                    display_fabric_menu();
                }

                break;


            // Fabric selection
            case FABRIC_MENU:

                if(key >= 1 && key <= 5)
                {
                    fabric = key;

                    state = FABRIC_SELECTED;

                    buzzer_start(100);

                    display_selected_fabric(fabric);
                }
                else if(key == BACK_KEY)
                {
                    state = MODE_SELECTED;

                    buzzer_start(100);

                    display_selected_mode(mode);
                }

                break;


            // Confirm fabric
            case FABRIC_SELECTED:

                if(key == BACK_KEY)
                {
                    state = FABRIC_MENU;

                    buzzer_start(100);

                    display_fabric_menu();
                }
                else if(key == CONFIRM_KEY)
                {
                    state = WATER_MENU;

                    buzzer_start(100);

                    display_water_menu();
                }

                break;


            // Water level selection
            case WATER_MENU:

                if(key >= 1 && key <= 3)
                {
                    water = key;

                    state = WATER_SELECTED;

                    buzzer_start(100);

                    display_selected_water(water);
                }
                else if(key == BACK_KEY)
                {
                    state = FABRIC_SELECTED;

                    buzzer_start(100);

                    display_selected_fabric(fabric);
                }

                break;


            // Confirm water level
            case WATER_SELECTED:

                if(key == BACK_KEY)
                {
                    state = WATER_MENU;

                    buzzer_start(100);

                    display_water_menu();
                }
                else if(key == CONFIRM_KEY)
                {
                    state = SUMMARY;

                    buzzer_start(100);

                    display_summary(mode, fabric, water);
                }

                break;


            // Display selected program
            case SUMMARY:

                if(key == BACK_KEY)
                {
                    state = WATER_SELECTED;

                    buzzer_start(100);

                    display_selected_water(water);
                }
                else if(key == CONFIRM_KEY)
                {
                    state = READY;

                    buzzer_start(100);

                    display_ready();
                }

                break;


            // Ready to start washing
            case READY:

                if(key == START_KEY)
                {
                    state = RUNNING;

                    buzzer_start(200);

                    start_cycle(mode, fabric, water);
                }
                else if(key == BACK_KEY)
                {
                    state = SUMMARY;

                    buzzer_start(100);

                    display_summary(mode, fabric, water);
                }
                else if(key == STOP_KEY)
                {
                    state = MENU;

                    buzzer_start(500);

                    display_menu();
                }

                break;


            // Automatic washing cycle
            case RUNNING:

                if(key == PAUSE_KEY)
                {
                    state = PAUSED;

                    buzzer_start(200);

                    pause_cycle();
                }
                else if(key == STOP_KEY)
                {
                    stop_cycle();

                    state = MENU;

                    buzzer_start(500);

                    display_menu();
                }
                else
                {
                    if(update_cycle() == 1)
                    {
                        state = COMPLETED;

                        buzzer_start(3000);

                        display_completed();
                    }
                }

                break;


            // Pause and Resume
            case PAUSED:

                if(key == PAUSE_KEY)
                {
                    state = RUNNING;

                    buzzer_start(200);

                    resume_cycle();
                }
                else if(key == STOP_KEY)
                {
                    stop_cycle();

                    state = MENU;

                    buzzer_start(500);

                    display_menu();
                }

                break;


            // Washing completed
            case COMPLETED:

                if(key == STOP_KEY)
                {
                    state = MENU;

                    buzzer_start(100);

                    display_menu();
                }

                break;
        }
    }
}