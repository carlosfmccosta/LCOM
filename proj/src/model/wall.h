#ifndef __WALL_H
#define __WALL_H

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "sprite.h"


struct wall;
typedef struct wall wall_t;
typedef struct {
    wall_t **walls;
    int count;
} wall_array_t;


//XPM here for now
// é só um retângulo branco, mais tarde podemos mudar se se justificar
static const char * wall_xpm[] = {
    "48 48 5",
    "   63",
    "X  12",
    ".  12",
    "o  28",
    "O  28",
    "                                                ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " ooooooooo ooooooooooooooo ooooooooooooooo oooo ",
    "                                                ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " oo ooooooooooooooo ooooooooooooooo ooooooooooo ",
    "                                                ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    " OOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OO ",
    "                                                ",
    " oooo ooooooooooooooo ooooooooooooooo ooooooooo ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    " OOOo OOOOOOOOOOOOOOo OOOOOOOOOOOOOOo OOOOOOOOO ",
    "                                                ",
    " oo ooooooooooooooo ooooooooooooooo ooooooooooo ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    " OO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOO ",
    "                                                ",
    " ooooooooo ooooooooooooooo ooooooooooooooo oooo ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " OOOOOOOOO oOOOOOOOOOOOOOO oOOOOOOOOOOOOOO oOOO ",
    " XXXXXXXXX .XXXXXXXXXXXXXX .XXXXXXXXXXXXXX .XXX ",
    " XXXXXXXXX .XXXXXXXXXXXXXX .XXXXXXXXXXXXXX .XXX ",
    " XXXXXXXXX .XXXXXXXXXXXXXX .XXXXXXXXXXXXXX .XXX ",
    "                                                "
    
};

wall_t* wall_init(int16_t start_x, int16_t start_y);
void destroy_wall(wall_t *wall);

int wall_draw(const wall_t *wall); 


bool collides_with_any_wall(sprite_t *sp, wall_array_t *wall_arr, int *dx, int *dy);

uint16_t get_wall_width(wall_t *wall);
uint16_t get_wall_height(wall_t *wall);
position_t * get_wall_pos(wall_t *wall);

extern const char *level1[];
extern const int LEVEL1_ROWS;
wall_array_t load_walls_from_array(const char **level, int rows, int tile_width, int tile_height);

sprite_t* get_wall_sprite(wall_t *wall);


#endif //__WALL_H
