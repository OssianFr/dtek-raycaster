// Author: Frans Nygren

#ifndef COLLISION_H
#define COLLISION_H

#include <stdbool.h>
#include "fixed.h"

bool collision_is_wall(int32_t x, int32_t y);
bool collision_can_move(int32_t x, int32_t y, int32_t radius);

#endif