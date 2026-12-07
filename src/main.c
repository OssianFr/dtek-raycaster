// Author: Ossian Franzén

#include "game_loop.h"
#include "input.h"
#include "displays.h"
#include "screen.h"
#include "dtekv-lib.h"

#define RUN_GAME_SW 7
#define RUN_SCENARIO_SW 4
#define SCENARIO_BINARY_DIGIT_1_SW 2
#define SCENARIO_BINARY_DIGIT_2_SW 3

void run_game(void) {
    game_init();
    game_loop();
}

void delay(int ticks) {
    if (ticks < 0) return;
    while (ticks > 0) {
        volatile int time_constant = 9700;
        while (time_constant > 0) time_constant--;
        ticks--;
    }
}

// 0: quit
// 1-3: run game with that map number (if we want to add more maps later)
// 4-6: run scenario with index (decision - 3)
int get_decision(void) {
    int sw = get_sw();
    int run_game = (sw >> RUN_GAME_SW) & 1;
    int run_scenario = (sw >> RUN_SCENARIO_SW) & 1;
    if (run_game && run_scenario) return 0;
    if (run_game) {
        return 1;
    }
    if (run_scenario) {
        int scenario_index = (
            ((sw >> SCENARIO_BINARY_DIGIT_1_SW) & 1) +
            ((sw >> (SCENARIO_BINARY_DIGIT_2_SW - 1)) & 0b10)
        );
        return (scenario_index > 0) ? scenario_index + 3 : 0;
    }
    return 0;
}

void display_decision(int decision) {
    switch (decision) {
        case 0:
            display_string("quit  ");
            break;
        case 1:
            display_string("play  ");
            break;
        case 2:
            display_string("play  ");
            break;
        case 3:
            display_string("play  ");
            break;
        case 4:
            display_string("scen 1");
            break;
        case 5:
            display_string("scen 2");
            break;
        case 6:
            display_string("scen 3");
            break;
    }
}

int main(void) {
    while(1) {
        // Check inputs to decide what to run
        // Press board button 1 to confirm
        int decision = 0;
        while(get_btn() != 1) {
            decision = get_decision();
            display_decision(decision);
        }
        // Wait a little so button doesnt trigger multiple times
        delay(100);
        if (decision == 0) break;
        if (decision >= 1 && decision <= 3) {
            run_game();
        }
        else if (decision >= 4 && decision <= 6) {
            render_scenario(decision - 3);
        }
    }
    print("Program terminated\n");
    display_string("      ");
    clear_screen();
    return 0;
}