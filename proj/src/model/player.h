#ifndef __PLAYER_H
#define __PLAYER_H

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"

struct player;
typedef struct player player_t;
#define PLAYER_SPEED 5

//XPM here for now
static const char * xpm[] = {
    "32 13 4",
    "  0",
    "x 2",
    "o 14",
    "+ 4",
    "                                ",
    "              xxx               ",
    "            xxxxxxx             ",
    "         xxxxxx+xxxxxx          ",
    "      xxxxxxx+++++xxxxxxx       ",
    "    xxxxxxx+++++++++xxxxxxx     ",
    "    xxxxxxx+++++++++xxxxxxx     ",
    "      xxxxxxx+++++xxxxxxx       ",
    "         xxxxxx+xxxxxx          ",
    "          ooxxxxxxxoo           ",
    "       ooo           ooo        ",
    "     ooo               ooo      ",
    "   ooo                   ooo    "};

player_t* player_init(int16_t start_x, int16_t start_y);
void destroy_player(player_t *player);

void player_move(player_t *player, int16_t dx, int16_t dy);
int player_draw(const player_t *player); 

// Function to check boundaries 
void player_check_bounds(player_t *player, unsigned int screen_width, unsigned int screen_height);

uint16_t get_player_width(player_t *player);
uint16_t get_player_height(player_t *player);
position_t * get_player_pos(player_t *player);

#endif //__PLAYER_H
