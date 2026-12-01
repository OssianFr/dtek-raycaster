#include "enemy.h"
#include "collision.h"
#include "worldMap.h"

typedef struct {
    int x;
    int y;
} Tile;

static Tile queue[mapWidth * mapHeight];
static bool visited[mapWidth][mapHeight];

void enemy_init(Enemy *enemy, int32_t x, int32_t y) {
    //initial position
    (*enemy).x = x;
    (*enemy).y = y;

    //initial health
    (*enemy).health = ENEMY_MAX_HEALTH;

    //movement against target
    (*enemy).target_x = x;
    (*enemy).target_y = y;
    (*enemy).has_target = false;

    (*enemy).attack_cooldown = 0;
    (*enemy).stun_timer = 0;
}

void enemy_take_damage(Enemy *enemy, int damage) {
    if (damage <= 0) {
        return;
    }

    (*enemy).health -= damage;

    if ((*enemy).health < 0) {
        (*enemy).health = 0;
    }
    (*enemy).stun_timer = ENEMY_STUN_DURATION;
}

bool enemy_is_alive(Enemy *enemy) {
    return (*enemy).health > 0;
}

static bool tile_is_open(int x, int y) {
    if (x < 0 || y < 0 || x >= mapWidth || y >= mapHeight) {
        return false;
    }
    return worldMap[x][y] == 0;
}

static bool enemy_path(Tile player_tile, Tile enemy_tile, Tile *next) {
    //reset visited tiles
    for (int x = 0; x < mapWidth; x++) {
        for (int y = 0; y < mapHeight; y++) {
            visited[x][y] = false;
        }
    }

    if (!tile_is_open(player_tile.x, player_tile.y) || !tile_is_open(enemy_tile.x, enemy_tile.y)) {
        return false;
    }

    //queu indices
    int head = 0;
    int tail = 0;

    //start searching from player to enemy
    queue[tail] = player_tile;
    tail++;

    visited[player_tile.x][player_tile.y] = true;

    //four possible directions 
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0,0, 1, -1};

    while (head < tail) {
        Tile current = queue[head];
        head++;

        //examine neighbouring tiles
        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if(!tile_is_open(nx, ny)) {
                continue;
            }

            if (visited[nx][ny]) {
                continue;
            }

            //enemy found
            if (nx == enemy_tile.x && ny == enemy_tile.y) {
                (*next) = current;
                return true;
            }
            visited[nx][ny] = true;
            queue[tail].x = nx;
            queue[tail].y = ny;
            tail++;
        }
    }
    //no path found...
    return false;
}

static void enemy_move(Enemy *enemy, int32_t target_x, int32_t target_y, unsigned int delta_ms) {

     // Calculate direction towards player
    int32_t dx = target_x - (*enemy).x;
    int32_t dy = target_y - (*enemy).y;

    // Approximate vector length
    int32_t abs_dx = (dx < 0) ? -dx : dx;
    int32_t abs_dy = (dy < 0) ? -dy : dy;

    int32_t length = abs_dx + abs_dy;

    if (length == 0) {
        return;
    }

    int32_t distance = (ENEMY_MOVE_SPEED * delta_ms) / 1000;

    int32_t new_x;
    int32_t new_y;

    //prevent going past player
    if (distance >= length) {
        new_x = target_x;
        new_y = target_y;
    } else {
        int32_t dir_x = F_DIV(dx, length);
        int32_t dir_y = F_DIV(dy, length);

        new_x = (*enemy).x + F_MUL(dir_x, distance);
        new_y = (*enemy).y + F_MUL(dir_y, distance);
    }

    //collision and wall sliding
    if (collision_can_move(new_x, (*enemy).y, ENEMY_RADIUS)) {
        (*enemy).x = new_x;
    }
     if (collision_can_move((*enemy).x, new_y, ENEMY_RADIUS)) {
        (*enemy).y = new_y;
    }
}

static bool enemy_is_touching_player(Enemy *enemy, Player *player) {
    int32_t dx = (*player).x - (*enemy).x;
    int32_t dy = (*player).y - (*enemy).y;
    int32_t radius = ENEMY_RADIUS + PLAYER_RADIUS;

    //early rejection
    if (dx > radius || dx < -radius || dy > radius || dy < -radius) {
        return false;
    }
    return (dx * dx + dy * dy) <= (radius * radius);
}

static void enemy_attack(Enemy *enemy, Player *player) {
    if ((*enemy).attack_cooldown == 0) {
        player_take_damage(player, ENEMY_DAMAGE);
        (*enemy).attack_cooldown = ENEMY_ATTACK_COOLDOWN;
    }
}

static void enemy_chase(Enemy *enemy, Player *player, unsigned int delta_ms) {
   
    //target reached?
    if ((*enemy).has_target) {
        if ((*enemy).x == (*enemy).target_x && (*enemy).y == (*enemy).target_y) {
            (*enemy).has_target = false;
        }
    }

    //continue towards target
    if((*enemy).has_target) {
        enemy_move(enemy, (*enemy).target_x, (*enemy).target_y, delta_ms);
        return;
    }

    Tile player_tile;
    player_tile.x = F_TO_INT((*player).x);
    player_tile.y = F_TO_INT((*player).y);

    Tile enemy_tile;
    enemy_tile.x = F_TO_INT((*enemy).x);
    enemy_tile.y = F_TO_INT((*enemy).y);

    //same tile: chase player directly
    if (player_tile.x == enemy_tile.x && player_tile.y == enemy_tile.y) {
        enemy_move(enemy, (*player).x, (*player).y, delta_ms);
        return;
    }

    // Return to the center of the current tile
    int32_t center_x = INT_TO_F(enemy_tile.x) + F_SCALE / 2;
    int32_t center_y = INT_TO_F(enemy_tile.y) + F_SCALE / 2;

    if ((*enemy).x != center_x || (*enemy).y != center_y) {
        (*enemy).target_x = center_x;
        (*enemy).target_y = center_y;
        (*enemy).has_target = true;

        enemy_move(enemy, center_x, center_y, delta_ms);
        return;
    }

    Tile next;

    if (enemy_path(player_tile, enemy_tile, &next)) {
        (*enemy).target_x = INT_TO_F(next.x) + F_SCALE / 2;
        (*enemy).target_y = INT_TO_F(next.y) + F_SCALE / 2;
        (*enemy).has_target = true;

        enemy_move(enemy, (*enemy).target_x, (*enemy).target_y, delta_ms);
    }
}

void enemy_update(Enemy *enemy, Player *player, unsigned delta_ms) {

    //dead enemy cannot move
    if (!enemy_is_alive(enemy) || !player_is_alive(player)) {
        return;
    } 

     // Update attack cooldown
    if ((*enemy).attack_cooldown > delta_ms) {
        (*enemy).attack_cooldown -= delta_ms;
    } else {
        (*enemy).attack_cooldown = 0;
    }

    if ((*enemy).stun_timer > 0) {
        if ((*enemy).stun_timer > delta_ms) {
            (*enemy).stun_timer -= delta_ms;
        } else {
            (*enemy).stun_timer = 0;
        }
        return;
    }

    // Move towards player if not touching
    if (!enemy_is_touching_player(enemy, player)) {
        enemy_chase(enemy, player, delta_ms);
    }

    // Attack if touching player
    if (enemy_is_touching_player(enemy, player)) {
        enemy_attack(enemy, player);
    }
}