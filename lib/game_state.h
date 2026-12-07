// Author: Frans Nygren

#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "player.h"

typedef enum {
    PLAYING,
    WON,
    LOST
} GameState;

GameState game_state_update(Player *player);

#endif