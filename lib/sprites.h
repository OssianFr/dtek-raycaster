// Sprites translated from png to 2D-array using dtekv-sprite-packer by Luracasmus
// https://github.com/Luracasmus/dtekv-sprite-packer

#ifndef SPRITES_H
#define SPRITES_H

#define ENEMY_SPRITE_WIDTH 166
#define ENEMY_SPRITE_HEIGHT 240

#define WEAPON_SPRITE_WIDTH 320
#define WEAPON_SPRITE_HEIGHT 168
#define WEAPON_TRANSPARENT_COLOR 77

#define MUZZLE_FLASH_SPRITE_WIDTH 240
#define MUZZLE_FLASH_SPRITE_HEIGHT 135
#define MUZZLE_FLASH_TRANSPARENT_COLOR 0

#define VICTORY_SCREEN_WIDTH 320
#define VICTORY_SCREEN_HEIGHT 180
#define VICTORY_TRANSPARENT_COLOR 0

#define DEATH_SCREEN_WIDTH 320
#define DEATH_SCREEN_HEIGHT 195
#define DEATH_TRANSPARENT_COLOR 0

extern const uint8_t enemy_sprite[ENEMY_SPRITE_HEIGHT][ENEMY_SPRITE_WIDTH];
extern const uint8_t weapon_sprite[WEAPON_SPRITE_HEIGHT][WEAPON_SPRITE_WIDTH];
extern const uint8_t muzzle_flash_sprite[MUZZLE_FLASH_SPRITE_HEIGHT][MUZZLE_FLASH_SPRITE_WIDTH];
extern const uint8_t victory_screen[VICTORY_SCREEN_HEIGHT][VICTORY_SCREEN_WIDTH];
extern const uint8_t death_screen[DEATH_SCREEN_HEIGHT][DEATH_SCREEN_WIDTH];

#endif