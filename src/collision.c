#include "collision.h"
#include "worldMap.h"
//#include "map.h"  NEED MAP FILE

static bool is_within_map(int map_x, int map_y) {
    if (map_x < 0 || map_y < 0) {
        return true;
    }
    if (map_x >= mapWidth || map_y >= mapHeight) {
        return true;
    }
    return false;
}

bool collision_is_wall(int32_t x, int32_t y) {
    if (x < 0 || y < 0) {
            return true;
        }

    int map_x = F_TO_INT(x);
    int map_y = F_TO_INT(y);

    if (!is_within_map(map_x, map_y)) {
        return true;
    }
    return worldMap[map_y][map_x] == 1;
}

bool collision_can_move(int32_t x, int32_t y, int32_t radius) {
    
    //check corners of collision box
    if (collision_is_wall(x - radius, y - radius)) {
        return false;
    }

    if (collision_is_wall(x + radius, y - radius)) {
        return false;
    }

    if (collision_is_wall(x - radius, y + radius)) {
        return false;
    }

    if (collision_is_wall(x + radius, y + radius)) {
        return false;
    }

    return true;
}