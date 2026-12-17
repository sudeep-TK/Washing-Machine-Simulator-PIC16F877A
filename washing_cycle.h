#ifndef WASHING_CYCLE_H
#define WASHING_CYCLE_H

void start_cycle(unsigned char mode,
                 unsigned char fabric,
                 unsigned char water);

unsigned char update_cycle(void);

void pause_cycle(void);
void resume_cycle(void);
void stop_cycle(void);

#endif