#include <stdbool.h>
#include "player.h"
#include "fixed.h"

#ifndef ENEMY_H
#define ENEMY_H
#define ENEMY_MAX_HEALTH 100
#define ENEMY_MOVE_SPEED INT_TO_F(2) //change later, 3 is just test
#define ENEMY_RADIUS 51 //approx .2 tiles in q24.8: CHANGE LATER IF NEEDED
#define ENEMY_ATTACK_COOLDOWN 1000
#define ENEMY_DAMAGE 10
#define ENEMY_STUN_DURATION 1000 //check in testing if 1000 is ok

typedef struct {
    int32_t x;
    int32_t y;
    int health;
    unsigned int attack_cooldown;
    int32_t target_x;
    int32_t target_y;
    bool has_target;

    unsigned int stun_timer;
} Enemy;

void enemy_init(Enemy *enemy, int32_t x, int32_t y);
void enemy_take_damage(Enemy *enemy, int damage);
bool enemy_is_alive(Enemy *enemy);
void enemy_update(Enemy *enemy, Player *player, unsigned int delta_ms);

#endif