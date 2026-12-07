// Author: Frans Nygren

#include "player.h"
#include "enemy.h"
#include "weapons.h"
#include "collision.h"
#include "screen.h"

void weapon_init(Weapon *weapon) {
    (*weapon).fire_cooldown = 0;
}

static bool hits_enemy(Enemy *enemy, int32_t x, int32_t y) {

    int32_t dx = F_SUB(x, (*enemy).x);
    int32_t dy = F_SUB(y, (*enemy).y);

    int32_t radius = ENEMY_RADIUS;

    if (dx > radius || dx < -radius || dy > radius || dy < -radius) {
        return false;
    }
    return (F_MUL(dx, dx) + F_MUL(dy, dy)) <= (F_MUL(radius, radius));
}

static void weapon_fire(Player *player, Enemy *enemy) {
    for (int32_t distance = 0; distance <= WEAPON_RANGE; distance += WEAPON_RAY_STEP) {
        int32_t x = (*player).x + F_MUL((*player).dir_x, distance);
        int32_t y = (*player).y + F_MUL((*player).dir_y, distance);

        if (collision_is_wall(x, y)) {
            return;
        }

        if(hits_enemy(enemy, x, y)) {
            enemy_stun(enemy);
            return;
        }
    }
}

void weapon_update(Weapon *weapon, Player *player, Enemy *enemy, bool fire, unsigned int delta_ms) {
    //dead players cannot fire
    if (!player_is_alive(player)) {
        return;
    }

    if ((*weapon).fire_cooldown > delta_ms) {
        (*weapon).fire_cooldown -= delta_ms;
    } else {
        (*weapon).fire_cooldown = 0;
    }

    //fire if button is pressed and weapon is ready to fire
    if (fire && (*weapon).fire_cooldown == 0) {
        weapon_fire(player, enemy);
        (*weapon).fire_cooldown = WEAPON_FIRE_COOLDOWN;
        draw_muzzle_flash();
    }
}