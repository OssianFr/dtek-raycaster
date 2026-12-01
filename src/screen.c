#include "screen.h"
#include "worldMap.h"
#include "fixed.h"
#include "player.h"
#include "dtekv-lib.h"
#include "sprites.h"

#define VGA_buf1 ((volatile char *)0x08000000)
#define VGA_buf2 (VGA_buf1 + (screenWidth * screenHeight * bytesPerPixel))
#define buf ((volatile unsigned int *)0x04000100)
#define back_buf (buf + 1)
#define stat_ctrl (buf + 3)

int draw_buf = 2;
int side;

struct vector2D {
    int32_t x;
    int32_t y;
};

struct vector2D player_pos;
struct vector2D camera_dir;
struct vector2D camera_plane;

int32_t abs(int32_t x) {
    return (x > 0) ? x : -x;
}

// Sends a ray from the x-coordinate x on the screen and returns the length perpendicular to the camera plane
// Based on the algorithm presented in https://lodev.org/cgtutor/raycasting.html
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
        if (worldMap[map.x][map.y] > 0) hit = 1;
    }

    // Calculate the perpendicular wall distance instead of euclidian distance to avoid fisheye effect
    // This can be calculated using the final values of the sideDist
    // Depending on whether the ray hit an x- or y-wall, we use the x- or y-component of sideDist
    // We also need to go one step back to account for ending up inside a wall
    if (side == 0) perpWallDist = (F_SUB(sideDist.x, deltaDist.x));
    else           perpWallDist = (F_SUB(sideDist.y, deltaDist.y));

    return perpWallDist;
}

// Draw a vertical line at x-coordinate x with a height proportional to perpWallDist
void drawLine(volatile char *VGA, int x, int32_t perpWallDist) {
    // The height of the line to draw on screen
    int lineHeight = F_TO_INT(F_DIV(INT_TO_F(screenHeight), perpWallDist));
    // Where to start and where to stop drawing
    int drawStart = (screenHeight / 2) - (lineHeight / 2);
    if (drawStart < 0) drawStart = 0;
    int drawEnd = (screenHeight / 2) + (lineHeight / 2);
    if (drawEnd > screenHeight) drawEnd = screenHeight - 1;

    // Chose the color
    int color = (side == 0) ? primaryColor : secondaryColor;

    // Draw the line in the current buffer
    for (int i = drawStart; i < drawEnd; i++) {
        VGA[(i * screenWidth) + x] = color;
    }
}

// Draw a pixel at coordinate (x, y)
void drawPixel(volatile char *VGA, int x, int y, uint8_t color) {
    if (x < 0 || x >= screenWidth) return;
    if (y < 0 || y >= screenHeight) return;
    VGA[x + (screenWidth * y)] = color;
}

// Draw a sprite with resolution width * height with top left corner at coordinates (x, y)
void drawSprite(volatile char *VGA, int x, int y, int width, int height, const uint8_t (*sprite)[width]) {
    for (int h = 0; h < height; h++) {
        for (int w = 0; w < width; w++) {
            drawPixel(VGA, x + w, y + h, sprite[h][w]);
        }
    }
}

// Draw a sprite with resolution width * height, scaled with scale_factor, with center at coordinates (x, y)
void drawScaledSprite(volatile char *VGA, int x, int y, int32_t scale_factor, int width, int height, const uint8_t (*sprite)[width]) {
    if (scale_factor <= 0) return;

    int32_t scaled_width = F_MUL(INT_TO_F(width), scale_factor);
    int32_t scaled_height = F_MUL(INT_TO_F(height), scale_factor);

    x = x - F_TO_INT(F_DIV(scaled_width, INT_TO_F(2)));
    y = y - F_TO_INT(F_DIV(scaled_height, INT_TO_F(2)));

    int32_t step_x = F_DIV(INT_TO_F(width), scaled_width);
    int32_t step_y = F_DIV(INT_TO_F(height), scaled_height);

    for (int h = 0; h < F_TO_INT(scaled_height); h++) {
        for (int w = 0; w < F_TO_INT(scaled_width); w++) {
            int sprite_x = F_TO_INT(F_MUL(INT_TO_F(w), step_x));
            int sprite_y = F_TO_INT(F_MUL(INT_TO_F(h), step_y));
            drawPixel(VGA, x + w, y + h, sprite[sprite_y][sprite_x]);
        }
    }
}

// Draw an enemy at a specific position on the map
void draw_enemy(struct vector2D enemy_pos) {
    
}

// Fill buffer with background color
void reset_buf(volatile char *VGA) {
    for (int i = 0; i < screenWidth * screenHeight; i++) VGA[i] = backgroundColor;
}

void display_screen(Player *player) {
    // Load player position and direction
    player_pos.x = (*player).x;
    player_pos.y = (*player).y;
    camera_dir.x = (*player).dir_x;
    camera_dir.y = (*player).dir_y;
    int32_t fov_scale_factor = F_DIV(INT_TO_F(2), INT_TO_F(3));
    camera_plane.x = F_MUL(fov_scale_factor, -camera_dir.y);
    camera_plane.y = F_MUL(fov_scale_factor, camera_dir.x);

    // Reset current buffer (the one not in frame)
    volatile char *VGA = (draw_buf == 1) ? VGA_buf1 : VGA_buf2;
    reset_buf(VGA);
    
    // Paint walls with raycasting
    for (int i = 0; i < screenWidth; i++) {
        drawLine(VGA, i, send_ray(i));
    }

    // Paint sprites
    int32_t scale_factor = F_DIV(INT_TO_F(1), INT_TO_F(2));
    drawScaledSprite(VGA, screenWidth/2, screenHeight/2, scale_factor, ENEMY_SPRITE_WIDTH, ENEMY_SPRITE_HEIGHT, enemy_sprite);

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