#include "timer.h"
#include "game_loop.h"
//set a limit to prevent falling behind in updates 
#define MAX_PENDING_TICKS 5

static void update_game(unsigned int delta_ms) {

    //update player & enemy conditions, handle collisions and weapons, check for objectives 

    (void)delta_ms;  //remove when logic is implemented
}

static void render_frame(void) {
    //integrate rendering
}

void game_loop(void) {
    //get tick counter value
    unsigned int last_tick = timer_get_ticks();
    
    while(1) {
        //how many ticks since last iteration
        unsigned int current_tick = timer_get_ticks();
        unsigned int pending_ticks = current_tick - last_tick;

        if (pending_ticks == 0) {
            continue;
        }

        last_tick = current_tick;

        // Skip excess ticks to avoid the spiral of death
        if (pending_ticks > MAX_PENDING_TICKS) {
            pending_ticks = MAX_PENDING_TICKS;
        }

        while (pending_ticks > 0) {
            update_game(TICK_MS);
            pending_ticks--;
        }

        render_frame();
    }
}



