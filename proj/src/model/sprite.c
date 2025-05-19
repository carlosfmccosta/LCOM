#include "sprite.h"

struct sprite {
    position_t* pos;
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

    position_t *pos = (position_t*) malloc(sizeof(position_t));
    if (pos == NULL) { /* Check if malloc worked correctly */
        free(sp);
        free(sprite_data);
        return NULL;
    }
    pos->x = x;
    pos->y = y;
    
    /* Add the data to sprite */
    sp->pos = pos;
    sp->img = img;

    return sp;
}

void destroy_sprite(sprite_t *sp) {
    if (sp == NULL) return;

    if (sp->img.bytes != NULL) {
        free(sp->img.bytes);
        sp->img.bytes = NULL;
    }

    if (sp->pos != NULL) {
        free(sp->pos);
        sp->pos = NULL;
    }

    free(sp);
}

int draw_sprite(const sprite_t *sp){
    if (draw_xpm(sp->img, sp->pos->x, sp->pos->y)){
        return 1;
    }
    return 0;
}

position_t* get_sprite_pos(sprite_t *sp) {
    return sp->pos;
}

uint16_t get_sprite_height(sprite_t *sp) {
    return sp->img.height;
}

uint16_t get_sprite_width(sprite_t *sp) {
    return sp->img.width;
}
