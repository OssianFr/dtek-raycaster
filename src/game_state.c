// Author: Frans Nygren

#include "fixed.h"
#include "game_state.h"
#include "worldMap.h"
#include "dtekv-lib.h"

GameState game_state_update(Player *player) {

    //lose condition
    if (!player_is_alive(player)) {
        return LOST;
    }
    //convert player position to map coordinates
    int player_x = F_TO_INT((*player).x);
    int player_y = F_TO_INT((*player).y);
    
    //win condition
    if (worldMap[player_x][player_y] == 2) {
        return WON;
    }

    return PLAYING;
}



