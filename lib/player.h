#ifndef PLAYER_H
#define PLAYER_H
#define PLAYER_MAX_HEALTH 100
#define PLAYER_MOVE_SPEED INT_TO_FIXED(3) //change later, 3 is just test
#define PLAYER_RADIUS 51 //approx .2 tiles in q24.8: CHANGE LATER IF NEEDED

#include <stdbool.h>
#include "fixed.h"

typedef struct {
    int32_t x;
    int32_t y;
    int32_t dir_x;
    int32_t dir_y;
    int direction_index;
    int health;
} Player;

void player_take_damage(Player *player, int damage);
bool player_is_alive(Player *player);

#endif