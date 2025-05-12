#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int16_t x;
    int16_t y;
    uint16_t width;
    uint16_t height;
    uint32_t color;
    // int speed;
} Player;

void player_init(Player *player, int16_t start_x, int16_t start_y, uint16_t width, uint16_t height, uint32_t color);
void player_move(Player *player, int16_t dx, int16_t dy);
void player_draw(const Player *player); 

// Function to check boundaries 
void player_check_bounds(Player *player, unsigned int screen_width, unsigned int screen_height);


#endif