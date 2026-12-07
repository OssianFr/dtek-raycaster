// Author: Frans Nygren

#ifndef WEAPON_H
#define WEAPON_H

#include <stdbool.h>
#include "fixed.h"
#include "player.h"
#include "enemy.h"

#define WEAPON_DAMAGE 20
#define WEAPON_FIRE_COOLDOWN 5000
#define WEAPON_RANGE INT_TO_F(8)
#define WEAPON_RAY_STEP 8

typedef  struct {
    unsigned int fire_cooldown;
} Weapon;

void weapon_init(Weapon *weapon);
void weapon_update(Weapon *weapon, Player *player, Enemy *enemy, bool fire, unsigned int delta_ms);

#endif