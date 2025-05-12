#include "sprite.h"

struct sprite {
    uint16_t x, y;
    xpm_image_t img;
};

sprite_t* create_sprite(xpm_map_t pic, uint16_t x, uint16_t y){
    sprite_t *sp = (sprite_t*) malloc(sizeof(sprite_t));
    if (sp == NULL) { /* Check if malloc worked correctly */
        return NULL;
    }

    xpm_image_t img;
    uint8_t* sprite_data = xpm_load(pic, XPM_INDEXED, &img);
    if (sprite_data == NULL) { /* Check if xpm_load worked correctly */
        free(sp);
        return NULL;
    }
    
    /* Add the data to sprite */
    sp->x = x;
    sp->y = y;
    sp->img = img;

    return sp;
}

void destroy_sprite(sprite_t *sp) {
    if (sp == NULL) return;

    if (sp->img.bytes != NULL) {
        free(sp->img.bytes);
        sp->img.bytes = NULL;
    }

    free(sp);
}

int draw_sprite(sprite_t *sp){
    if (draw_xpm(sp->img, sp->x, sp->y)){
        return 1;
    }
    return 0;
}
