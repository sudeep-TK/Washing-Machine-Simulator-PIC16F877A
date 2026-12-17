#ifndef WASHING_MACHINE_H
#define WASHING_MACHINE_H

#define POWER_KEY 0

#define QUICK_WASH  1
#define NORMAL_WASH 2
#define HEAVY_WASH  3

#define COTTON 1
#define SILK   2
#define WOOL   3
#define JEANS  4
#define MIXED  5

#define WATER_LOW    1
#define WATER_MEDIUM 2
#define WATER_HIGH   3

#define START_KEY 4
#define PAUSE_KEY 5
#define STOP_KEY  6

#define CONFIRM_KEY '#'
#define BACK_KEY    '*'

// Power functions
void display_power_off(void);
void display_power_on(void);

// Wash mode functions
void display_menu(void);
void display_selected_mode(unsigned char mode);

// Fabric functions
void display_fabric_menu(void);
void display_selected_fabric(unsigned char fabric);

// Water level functions
void display_water_menu(void);
void display_selected_water(unsigned char water);

// Summary function
void display_summary(unsigned char mode,
                     unsigned char fabric,
                     unsigned char water);

// Operation control functions
void display_ready(void);
void display_running(unsigned char time);
void display_paused(unsigned char time);
void display_completed(void);
void display_time(unsigned char time);

#endif