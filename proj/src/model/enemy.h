#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"

struct enemy;
typedef struct enemy enemy_t;
#define ENEMY_SPEED 5
#define INITIAL_ENEMIES 5
#define ADD_ENEMIES 3
#define MAX_ENEMIES 15

//XPM here for now
static const char * enemy_xpm[] = {
      "32 13 4",
    "  0",
    "x 2",
    "o 25",
    "+ 3",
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

enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);

void enemy_move(enemy_t *enemy);
int enemy_draw(const enemy_t *enemy); 

// Function to check boundaries 
void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);
int create_enemies(enemy_t** enemies, int start_x, int start_y, int num);
void move_enemies(enemy_t** enemy,unsigned int screen_width, unsigned int screen_height);
int draw_enemies(enemy_t** enemy);
void destroy_enemies(enemy_t** enemy);

#endif 
