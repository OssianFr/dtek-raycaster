#ifndef SCREEN_H
#define SCREEN_H
#define screenWidth 320
#define screenHeight 240
#define bytesPerPixel 1
#define roofColor       0b11011010
#define groundColor     0b10010000
#define wallColor       0b11011000
#define wallShadedColor 0b10110100

#include "player.h"

void display_screen(Player *player);

#endif