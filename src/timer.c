// Author: Frans Nygren

#include "timer.h"
#define TIMER_IRQ 16

extern void enable_interrupt(void);

static volatile unsigned int game_ticks = 0;

// Memory-mapped timer registers
static volatile unsigned short *const status = (volatile unsigned short*) 0x04000020;

static volatile unsigned short *const control = (volatile unsigned short*) 0x04000024;

static volatile unsigned short *const period_low = (volatile unsigned short*) 0x04000028;

static volatile unsigned short *const period_high = (volatile unsigned short*) 0x0400002C;


void timer_init(void) {
    unsigned int period = (30000000 / TICK_RATE) - 1;

    *period_low = period & 0xFFFF;
    *period_high = period >> 16;

    game_ticks = 0;
    *status = 0;
    *control = 0x7;

    enable_interrupt();
}

void handle_interrupt(unsigned cause) {
    if (cause == TIMER_IRQ) {
        *status = 0;
        game_ticks++;
    }
}

unsigned int timer_get_ticks(void) {
    return game_ticks;
}