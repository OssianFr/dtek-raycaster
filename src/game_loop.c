// Author: Frans Nygren and Ossian Franzén

#include "timer.h"
#include "game_loop.h"
#include "player.h"
#include "worldMap.h"
#include "fixed.h"
#include "input.h"
#include "screen.h"
#include "enemy.h"
#include "weapons.h"
#include "game_state.h"
#include "direction.h"
#include "counters.h"
#include "dtekv-lib.h"

//set a limit to prevent falling behind in updates 
#define MAX_PENDING_TICKS 5

GameState game_state;
Player player;
Input inputs;
Enemy enemy;
Weapon weapon;


void game_init() {
    game_state = PLAYING;
    inputs = (Input){0};
    player_init(&player, INT_TO_F(mapStartX) + F_SCALE / 2, INT_TO_F(mapStartY) + F_SCALE / 2);
    enemy_init(&enemy, INT_TO_F(enemyMapStartX) + F_SCALE / 2, INT_TO_F(enemyMapStartY) + F_SCALE / 2);
    weapon_init(&weapon);
    timer_init();
}

static void update_game(unsigned int delta_ms) {

    // Stop gameplay if the game has ended
    if (game_state != PLAYING) {
        return;
    }

    //update player & enemy conditions, handle collisions and weapons, check for objectives
    get_inputs(&inputs);
    player_update(&player, &inputs, delta_ms);
    weapon_update(&weapon, &player, &enemy, inputs.fire, delta_ms);
    enemy_update(&enemy, &player, delta_ms);

    // Check win and loss conditions
    game_state = game_state_update(&player);
}

static void render_frame(void) {
    display_screen(&player, &enemy);
}

void game_loop(void) {
    print("Game started\n");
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

        if (game_state == WON) {
            show_victory_screen();
            break;
        }
        if (game_state == LOST) {
            show_death_screen();
            break;
        }
        render_frame();
    }
    print("Game finished\n");
}

// Used for performance analysis
void render_scenario(int scenario_index) {
    print("Rendering scenario ");
    print_dec(scenario_index);
    print(": ");

    int player_x = 1; int player_y = 1;
    int player_dir_x = 0; int player_dir_y = 0;
    int enemy_x = 30; int enemy_y = 30;

    switch(scenario_index) {
        case 1:
            print(" no visible enemies\n");
            break;
        case 2:
            print(" visiable enemy far away\n");
            player_dir_x = 30;
            player_dir_y = 30;
            enemy_x = 2;
            enemy_y = 10;
            break;
        case 3:
            print(" visible enemy close up\n");
            enemy_x = 2;
            enemy_y = 1;
            break;
        default:
            print(" unknown scenario, returning\n");
            return;
    }

    player_init(&player, INT_TO_F(player_x) + F_SCALE / 2, INT_TO_F(player_y) + F_SCALE / 2);
    player.dir_x = direction_x[player_dir_x];
    player.dir_y = direction_y[player_dir_y];
    enemy_init(&enemy, INT_TO_F(enemy_x) + F_SCALE / 20, INT_TO_F(enemy_y) + F_SCALE / 2);
    
    clear_counters();
    render_frame();
    Counters counters = (Counters){0};
    read_counters(&counters);
    print_counters(&counters);
}
