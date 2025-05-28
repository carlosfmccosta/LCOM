#ifndef __PLAYER_H
#define __PLAYER_H

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "assets/player/walk.h"
#include "assets/player/idle.h"
#include "assets/player/shoot.h"

struct player;
typedef struct player player_t;

#define PLAYER_SPEED 5

typedef enum {
    A_WALK,
    A_SHOOT,
    A_IDLE
} action;

player_t* player_init(int16_t start_x, int16_t start_y);
void destroy_player(player_t *player);

void player_move(player_t *player, int16_t dx, int16_t dy);
int player_draw(const player_t *player); 

// Function to check boundaries 
void player_check_bounds(player_t *player, unsigned int screen_width, unsigned int screen_height);

uint16_t get_player_width(player_t *player);
uint16_t get_player_height(player_t *player);
position_t * get_player_pos(player_t *player);
unsigned int get_player_health(player_t *player);
sprite_t* get_player_sprite(player_t *player);

#endif //__PLAYER_H
