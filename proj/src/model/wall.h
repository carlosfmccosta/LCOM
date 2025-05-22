#ifndef __WALL_H
#define __WALL_H

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"

struct wall;
typedef struct wall wall_t;


//XPM here for now
// é só um retângulo branco, mais tarde podemos mudar se se justificar
static const char * xpm[] = {
    "32 13 1",
    "w c #FFFFFF",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww",
    "wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww"
};

wall_t* wall_init(int16_t start_x, int16_t start_y);
void destroy_wall(wall_t *wall);

int wall_draw(const wall_t *wall); 

// Function to check boundaries 
void wall_check_bounds(wall_t *wall, unsigned int screen_width, unsigned int screen_height);

uint16_t get_wall_width(wall_t *wall);
uint16_t get_wall_height(wall_t *wall);
position_t * get_wall_pos(wall_t *wall);

#endif //__WALL_H
