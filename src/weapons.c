#include "player.h"
#include "enemy.h"
#include "weapons.h"
#include "collision.h"

void weapon_init(Weapon *weapon) {
    (*weapon).fire_cooldown = 0;
}

static bool hits_enemy(Enemy *enemy, int32_t x, int32_t y) {
    if (!enemy_is_alive(enemy)) {
        return false;
    }

    int32_t dx = x - (*enemy).x;
    int32_t dy = y - (*enemy).y;

    int32_t radius = ENEMY_RADIUS;

    if (dx > radius || dx < -radius || dy > radius || dy < -radius) {
        return false;
    }
    return (dx * dx + dy * dy) <= (radius * radius);
}

static void weapon_fire(Player *player, Enemy *enemy) {
    for (int32_t distance = 0; distance <= WEAPON_RANGE; distance += WEAPON_RAY_STEP) {
        int32_t x = (*player).x + F_MUL((*player).dir_x, distance);
        int32_t y = (*player).y + F_MUL((*player).dir_y, distance);

        if (collision_is_wall(x, y)) {
            return;
        }

        if(hits_enemy(enemy, x, y)) {
            enemy_take_damage(enemy, WEAPON_DAMAGE);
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

    //fire if button is pressed and weapon si s ready to fire
    if (fire && (*weapon).fire_cooldown == 0) {
        weapon_fire(player, enemy);
        (*weapon).fire_cooldown = WEAPON_FIRE_COOLDOWN;
    }
}