#ifndef BUZZER_H
#define BUZZER_H

#define BUZZER RC1
#define BUZZER_DDR TRISC1

void init_buzzer(void);
void buzzer_start(unsigned int duration);
void buzzer_update(void);

#endif