// Author: Frans Nygren

#ifndef TIMER_H
#define TIMER_H

#define TICK_RATE 50
#define TICK_MS (1000 / TICK_RATE)

void timer_init(void);
unsigned int timer_get_ticks(void);

#endif