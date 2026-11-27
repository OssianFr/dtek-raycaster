#ifndef SCREEN_H
#define SCREEN_H
#define screenWidth 320
#define screenHeight 240
#define bytesPerPixel 1
#define backgroundColor 0x00
#define primaryColor 0xff
#define secondaryColor 0b110110110

#include "player.h"

void display_screen(Player *player);

#endif