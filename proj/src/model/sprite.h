#ifndef __SPRITE_H
#define __SPRITE_H

#include "controller/video_gr/video_gr.h"
#include "position.h"
#include <lcom/lcf.h>

struct sprite;
typedef struct sprite sprite_t;

sprite_t* create_sprite(xpm_map_t pics[], unsigned int size, uint16_t x, uint16_t y);
void destroy_sprite(sprite_t* sp);

int draw_sprite(const sprite_t* sp);
int draw_sprite_animate(sprite_t* sp);

position_t* get_sprite_pos(sprite_t *sp);
uint16_t get_sprite_height(sprite_t *sp);
uint16_t get_sprite_width(sprite_t *sp);

void set_sprite_curr(sprite_t* sp, unsigned int curr);

#endif //__SPRITE_H
