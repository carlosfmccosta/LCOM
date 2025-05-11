#ifndef _SPRITE_H_
#define _SPRITE_H_

#include "controller/video_gr/video_gr.h"

#include <lcom/lcf.h>

typedef struct {
    uint16_t x, y;
    xpm_image_t img;
} sprite_t;

sprite_t* (create_sprite)(xpm_map_t pic, uint16_t x, uint16_t y);

void (destroy_sprite)(sprite_t *sp);

int (draw_sprite)(sprite_t *sp);

#endif 
