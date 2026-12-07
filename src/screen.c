// Author: Ossian Franzén

#include "screen.h"
#include "worldMap.h"
#include "fixed.h"
#include "player.h"
#include "enemy.h"
#include "dtekv-lib.h"
#include "sprites.h"

#define VGA_buf1 ((volatile char *)0x08000000)
#define VGA_buf2 (VGA_buf1 + (screenWidth * screenHeight * bytesPerPixel))
#define buf ((volatile unsigned int *)0x04000100)
#define back_buf (buf + 1)
#define stat_ctrl (buf + 3)

int draw_buf = 2;
int side;
int draw_exit_color;
int flash = 0;
int32_t fov_scale_factor = F_DIV(INT_TO_F(2), INT_TO_F(3));
int32_t line_depths[screenWidth];

struct vector2D {
    int32_t x;
    int32_t y;
};

struct vector2D player_pos;
struct vector2D camera_dir;
struct vector2D camera_plane;
struct vector2D enemy_pos;

int32_t abs(int32_t x) {
    return (x > 0) ? x : -x;
}

// Sends a ray from the x-coordinate x on the screen and returns the length perpendicular to the camera plane
// Based on the algorithm presented here: https://lodev.org/cgtutor/raycasting.html
int32_t send_ray(int x) {
    // Setup

    // Right side of the screen gets coordinate 1, center gets 0, left gets -1
    // camera_x = 2 * x / width - 1
    int32_t camera_x = F_SUB(F_DIV(F_MUL(INT_TO_F(2), INT_TO_F(x)), INT_TO_F(screenWidth)), INT_TO_F(1));

    struct vector2D ray_dir; // ray = dir + (camera_x * plane)
    ray_dir.x = F_ADD(camera_dir.x, F_MUL(camera_plane.x, camera_x));
    ray_dir.y = F_ADD(camera_dir.y, F_MUL(camera_plane.y, camera_x));

    struct vector2D map; // Which part of the map grid we are currently in
    map.x = F_TO_INT(player_pos.x);
    map.y = F_TO_INT(player_pos.y);

    struct vector2D deltaDist; // Ray length from one x or y intersection to the next x or y intersection
    deltaDist.x = (ray_dir.x == 0) ? INT32_MAX : abs(F_DIV(INT_TO_F(1), ray_dir.x));
    deltaDist.y = (ray_dir.y == 0) ? INT32_MAX : abs(F_DIV(INT_TO_F(1), ray_dir.y));
    
    struct vector2D sideDist; // Ray length from current position to next x or y intersection with the map grid
    int32_t perpWallDist; // Used to calculate the ray length
    struct vector2D step; // What x- or y-direction to step in (+1 or -1)
    int hit = 0; // If a wall was hit
    // int side; If the hit was a north/south or east/west wall. Stored as a field to be used when drawing

    // Calculate step and initial sideDist
    if (ray_dir.x == 0) {
        step.x = 0;
        sideDist.x = INT32_MAX;
    } else if (ray_dir.x < 0) {
        step.x = -1;
        sideDist.x = F_MUL(F_SUB(player_pos.x, INT_TO_F(map.x)), deltaDist.x);
    } else {
        step.x = 1;
        sideDist.x = F_MUL(F_SUB(F_ADD(INT_TO_F(map.x), INT_TO_F(1)), player_pos.x), deltaDist.x);
    }

    if (ray_dir.y == 0) {
        step.y = 0;
        sideDist.y = INT32_MAX;
    } else if (ray_dir.y < 0) {
        step.y = -1;
        sideDist.y = F_MUL(F_SUB(player_pos.y, INT_TO_F(map.y)), deltaDist.y);
    } else {
        step.y = 1;
        sideDist.y = F_MUL(F_SUB(F_ADD(INT_TO_F(map.y), INT_TO_F(1)), player_pos.y), deltaDist.y);
    }

    // DDA
    while (hit == 0) {
        // Jump to the next map square, either in x- or y-direction
        if (sideDist.x < sideDist.y) {
            sideDist.x += deltaDist.x;
            map.x += step.x;
            side = 0;
        } else {
            sideDist.y += deltaDist.y;
            map.y += step.y;
            side = 1;
        }
        // Check for collision
        int tile = worldMap[map.x][map.y];
        if (tile > 0) {
            hit = 1;
            // Mark if we hit the exit
            if (tile == 2) {
                draw_exit_color = 1;
            }
            else {
                draw_exit_color = 0;
            }
        }
    }

    // Calculate the perpendicular wall distance instead of euclidian distance to avoid fisheye effect
    // This can be calculated using the final values of the sideDist
    // Depending on whether the ray hit an x- or y-wall, we use the x- or y-component of sideDist
    // We also need to go one step back to account for ending up inside a wall
    if (side == 0) perpWallDist = (F_SUB(sideDist.x, deltaDist.x));
    else           perpWallDist = (F_SUB(sideDist.y, deltaDist.y));

    // Store perpendicular wall distance to later determine if sprites are in front of walls or not
    line_depths[x] = perpWallDist;

    return perpWallDist;
}

// Draw a vertical line at x-coordinate x with a height proportional to perpWallDist
void draw_line(volatile char *VGA, int x, int32_t perpWallDist) {
    // The height of the line to draw on screen
    int lineHeight = F_TO_INT(F_DIV(INT_TO_F(screenHeight), perpWallDist));
    // Where to start and where to stop drawing
    int drawStart = (screenHeight / 2) - (lineHeight / 2);
    if (drawStart < 0) drawStart = 0;
    int drawEnd = (screenHeight / 2) + (lineHeight / 2);
    if (drawEnd > screenHeight) drawEnd = screenHeight;

    // Chose the color
    
    int color;
    if (draw_exit_color) color = exitColor;
    else color = (side == 0) ? wallColor : wallShadedColor;

    // Draw the line in the current buffer
    for (int i = drawStart; i < drawEnd; i++) {
        VGA[(i * screenWidth) + x] = color;
    }
}

// Draw a sprite with resolution width * height with top left corner at coordinates (x, y)
// transparent argument is the color to be considered transparent
void draw_sprite(volatile char *VGA, int x, int y, int width, int height, const uint8_t (*sprite)[width], uint8_t transparent) {
    for (int h = 0; h < height; h++) {
        for (int w = 0; w < width; w++) {
            uint8_t color = sprite[h][w];
            if (color == transparent) continue;
            VGA[(x + w) + (screenWidth * (y + h))] = color;
        }
    }
}

// Draw a sprite with resolution width * height, scaled with scale_factor, with center at coordinates (x, y)
void draw_scaled_sprite(volatile char *VGA, int x, int y, int32_t depth, int32_t scale_factor, int width, int height, const uint8_t (*sprite)[width]) {
    // Make sure scale factor is in bounds: 0 < scale_factor < 2
    if (scale_factor <= 0) return;
    if (scale_factor >= INT_TO_F(2)) scale_factor = INT_TO_F(2);

    // Calculate scaled dimensions
    int32_t scaled_width = F_MUL(INT_TO_F(width), scale_factor);
    int32_t scaled_height = F_MUL(INT_TO_F(height), scale_factor);
    int draw_width = F_TO_INT(scaled_width);
    int draw_height = F_TO_INT(scaled_height);
    if (draw_width <= 0 || draw_height <= 0) return;

    // Calculate bounds (including centering the sprite)
    int start_x = x - (draw_width / 2);
    int start_y = y - (draw_height / 2);
    int w_start = (start_x < 0) ? -start_x : 0;
    int w_end = (start_x + draw_width > screenWidth) ? (screenWidth - start_x) : draw_width;
    int h_start = (start_y < 0) ? -start_y : 0;
    int h_end = (start_y + draw_height > screenHeight) ? (screenHeight - start_y) : draw_height;
    
    // Calculate size of steps in the sprite array
    // scale_factor < 1 means skipping over pixels (larger steps)
    // scale_factor > 1 means reading the same sprite pixel multiple times (smaller steps)
    int32_t step_x = F_DIV(INT_TO_F(width), scaled_width);
    int32_t step_y = F_DIV(INT_TO_F(height), scaled_height);
    if (step_x <= 0) step_x = 1;
    if (step_y <= 0) step_y = 1;
    int32_t current_step_x = (start_x < 0) ? (F_MUL(step_x, INT_TO_F(w_start))) : 0;
    int32_t start_step_y = (start_y < 0) ? (F_MUL(step_y, INT_TO_F(h_start))) : 0;
    int32_t current_step_y = start_step_y;

    // Draw sprite on screen
    for (int w = w_start; w < w_end; w++) {
        int screen_x = start_x + w;

        // Check if wall or sprite is closer to player
        if (depth >= line_depths[screen_x]) continue;

        // Fixate x index and paint a whole vertical line
        int sprite_x = F_TO_INT(current_step_x);
        if (sprite_x >= width) sprite_x = width - 1;
        current_step_y = start_step_y;
        for (int h = h_start; h < h_end; h++) {
            int screen_y = start_y + h;
            int sprite_y = F_TO_INT(current_step_y);
            if (sprite_y >= height) sprite_y = height - 1;
            VGA[screen_x + (screenWidth * screen_y)] = sprite[sprite_y][sprite_x];
            current_step_y += step_y;
        }
        current_step_x += step_x;
    }
}

// Draw an enemy at a specific position on the map
void draw_enemy(volatile char *VGA, struct vector2D enemy_pos) {
    struct vector2D relative_coords = {
        .x = F_SUB(enemy_pos.x, player_pos.x),
        .y = F_SUB(enemy_pos.y, player_pos.y)
    };
    // Translate to camera coordinates using inverse camera matrix which simplifies to
    //                       [camera_dir.y  -camera_dir.x]
    // 1/-fov_scale factor * [-plane.y      plane.x      ]
    int32_t det = F_DIV(INT_TO_F(1), -fov_scale_factor);
    struct vector2D camera_coords = {
        .x = F_MUL(det, F_ADD(F_MUL(camera_dir.y, relative_coords.x), F_MUL(-camera_dir.x, relative_coords.y))),
        .y = F_MUL(det, F_ADD(F_MUL(-camera_plane.y, relative_coords.x), F_MUL(camera_plane.x, relative_coords.y)))
    };
    // Enemy is behind the player
    if (camera_coords.y <= 0) return;
    // x = (screenWidth / 2) * (1 + (camera_coords.x / camera_coords.y)
    int x = F_TO_INT(F_MUL(F_DIV(INT_TO_F(screenWidth), INT_TO_F(2)), F_ADD(INT_TO_F(1), F_DIV(camera_coords.x, camera_coords.y))));
    // camera_coords.y represents perpendicular distance from camera plane to enemy
    int32_t scale_factor = F_DIV(INT_TO_F(1), camera_coords.y);

    draw_scaled_sprite(VGA, x, screenHeight / 2, camera_coords.y, scale_factor, ENEMY_SPRITE_WIDTH, ENEMY_SPRITE_HEIGHT, enemy_sprite);
}

// Draw the player weapon
void draw_weapon(volatile char *VGA, int flash) {
    if (flash == 1) {
        int muzzle_x = (screenWidth - MUZZLE_FLASH_SPRITE_WIDTH) / 2;
        int muzzle_y = 95; // y = 95 makes muzzle appear in line with the weapon sprite
        draw_sprite(VGA, muzzle_x, muzzle_y, MUZZLE_FLASH_SPRITE_WIDTH, MUZZLE_FLASH_SPRITE_HEIGHT, muzzle_flash_sprite, MUZZLE_FLASH_TRANSPARENT_COLOR);
    }
    draw_sprite(VGA, 0, screenHeight - WEAPON_SPRITE_HEIGHT, WEAPON_SPRITE_WIDTH, WEAPON_SPRITE_HEIGHT, weapon_sprite, WEAPON_TRANSPARENT_COLOR);
}

void draw_muzzle_flash(void) {
    flash = 1;
}

// Fill buffer with ground and roof color
void reset_buf(volatile char *VGA) {
    int length = screenWidth * screenHeight;
    for (int i = 0; i < length / 2; i++) VGA[i] = roofColor;
    for (int i = length / 2; i < length; i++) VGA[i] = groundColor;
}

void display_screen(Player *player, Enemy *enemy) {
    // Load player position and direction
    player_pos.x = (*player).x;
    player_pos.y = (*player).y;
    camera_dir.x = (*player).dir_x;
    camera_dir.y = (*player).dir_y;
    camera_plane.x = F_MUL(fov_scale_factor, -camera_dir.y);
    camera_plane.y = F_MUL(fov_scale_factor, camera_dir.x);

    // Load enemy position
    enemy_pos.x = (*enemy).x;
    enemy_pos.y = (*enemy).y;

    // Reset current buffer (the one not in frame)
    volatile char *VGA = (draw_buf == 1) ? VGA_buf1 : VGA_buf2;
    reset_buf(VGA);
    
    // Paint walls with raycasting
    for (int i = 0; i < screenWidth; i++) {
        draw_line(VGA, i, send_ray(i));
    }

    // Paint sprites
    draw_enemy(VGA, enemy_pos);
    draw_weapon(VGA, flash);
    flash = 0;

    // Swap buffers. Any write to buffer triggers a swap with back_buffer
    *back_buf = (unsigned int)((draw_buf == 1) ? VGA_buf1 : VGA_buf2);
    *buf = 0;

    // Wait for swap to finish
    while(1) {
        if ((*stat_ctrl & 1) == 0) break;
    }

    // Track current buffer in frame
    if (draw_buf == 1) draw_buf = 2;
    else               draw_buf = 1;
}

void show_victory_screen(void) {
    volatile char *VGA = (draw_buf == 1) ? VGA_buf1 : VGA_buf2;
    int y = (screenHeight - VICTORY_SCREEN_HEIGHT) / 2;
    draw_sprite(VGA, 0, y, VICTORY_SCREEN_WIDTH, VICTORY_SCREEN_HEIGHT, victory_screen, VICTORY_TRANSPARENT_COLOR);
    *back_buf = (unsigned int)((draw_buf == 1) ? VGA_buf1 : VGA_buf2);
    *buf = 0;
}

void show_death_screen(void) {
    volatile char *VGA = (draw_buf == 1) ? VGA_buf1 : VGA_buf2;
    draw_scaled_sprite(VGA, screenWidth / 2, screenHeight / 4, INT_TO_F(0), INT_TO_F(2), ENEMY_SPRITE_WIDTH, ENEMY_SPRITE_HEIGHT, enemy_sprite);
    int y = (screenHeight - DEATH_SCREEN_HEIGHT) / 2;
    draw_sprite(VGA, 0, y, DEATH_SCREEN_WIDTH, DEATH_SCREEN_HEIGHT, death_screen, DEATH_TRANSPARENT_COLOR);
    *back_buf = (unsigned int)((draw_buf == 1) ? VGA_buf1 : VGA_buf2);
    *buf = 0;
}

void clear_screen(void) {
    for (int i = 0; i < screenWidth * screenHeight * 2; i++) {
        VGA_buf1[i] = 0;
    }
}