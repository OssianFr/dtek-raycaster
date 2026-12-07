// Author: Frans Nygren

#include "fixed.h"
#include "player.h"
#include "direction.h"
#include "collision.h"
#include <stdbool.h>
#include "input.h"
#include "dtekv-lib.h"

void player_init(Player *player, int32_t x, int32_t y) {
    //initial position
    (*player).x = x;
    (*player).y = y;

    //initial direction
    (*player).direction_index = 0;
    (*player).dir_x = direction_x[0];
    (*player).dir_y = direction_y[0];

    //initial health
    (*player).health = PLAYER_MAX_HEALTH;

}

static void player_move(Player *player, unsigned int delta_ms, int movement) {
    //distance, 1000 because velocity is square/second
    int32_t distance = (PLAYER_MOVE_SPEED * (int32_t)delta_ms) / 1000;

    distance = distance * movement;

    //calculate new position
    int32_t new_x = (*player).x + F_MUL((*player).dir_x, distance);
    int32_t new_y = (*player).y + F_MUL((*player).dir_y, distance);

    if(collision_can_move(new_x, (*player).y, PLAYER_RADIUS)) {
         (*player).x = new_x;
    }

     if(collision_can_move((*player).x, new_y, PLAYER_RADIUS)) {
         (*player).y = new_y;
    }
}

static void player_rotate(Player *player, int rotation){
    // add NUM_DIRECTIONS to avoid negative indices when rotating left
    (*player).direction_index = ((*player).direction_index - rotation + NUM_DIRECTIONS) % NUM_DIRECTIONS;
    
    (*player).dir_x = direction_x[(*player).direction_index];
    (*player).dir_y = direction_y[(*player).direction_index];
}

void player_take_damage(Player *player, int damage) {
    if (damage <= 0) {
        return;
    }

    (*player).health -= damage;

    if ((*player).health < 0) {
        (*player).health = 0;
    } 
}

bool player_is_alive(Player *player) {
    return (*player).health > 0;
}

void player_update(Player *player, Input *input, unsigned int delta_ms) {
    int movement = 0;
    int rotation = 0;
    if ((*input).move_forwards) {
        movement++;
    }

    if ((*input).move_backwards) {
        movement--;
    }

    if ((*input).rotate_left) {
        rotation++;
    }

    if ((*input).rotate_right) {
        rotation--;
    }

    if (movement != 0) {
        player_move(player, delta_ms, movement);
    }

    if (rotation != 0) {
        player_rotate(player, rotation);
    }
}

