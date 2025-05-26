#include "wall.h"
#include "../controller/video_gr/video_gr.h"

struct wall {
    sprite_t *sprite;
};

wall_t* wall_init(int16_t start_x, int16_t start_y) {
    xpm_map_t my_xpm = wall_xpm;
    sprite_t* sp = create_sprite(my_xpm, start_x, start_y);
    if (sp == NULL) { /* Error Creating Sprite */ 
        return NULL;
    }

    wall_t *wall = (wall_t*) malloc(sizeof(wall_t));
    if (wall == NULL) { /* Error Creating wall */ 
        free(sp);
        return NULL;
    }

    wall->sprite = sp;
    return wall;
}

void destroy_wall(wall_t *wall) {
    destroy_sprite(wall->sprite);
    free(wall);
}


int wall_draw(const wall_t *wall) {
    if (draw_sprite(wall->sprite)){
        return 1;
    }
    return 0; 
}

//Getters
uint16_t get_wall_width(wall_t *wall) {
    return get_sprite_width(wall->sprite);
}

uint16_t get_wall_height(wall_t *wall) {
    return get_sprite_height(wall->sprite);
}

position_t * get_wall_pos(wall_t *wall) {
    return get_sprite_pos(wall->sprite);
}

// Function to keep player within screen boundaries
void wall_check_bounds(wall_t *wall, unsigned int screen_width, unsigned int screen_height) {
    uint16_t width = get_wall_width(wall);
    uint16_t height = get_wall_height(wall);
    position_t *pos = get_wall_pos(wall);

    if (pos->x < 0) {
        pos->x = 0;
    }
    if (pos->y < 0) {
        pos->y = 0;
    }
    if (pos->x + width > (int16_t)screen_width) {
        pos->x = screen_width - width;
    }
    if (pos->y + height > (int16_t)screen_height) {
        pos->y = screen_height - height;
    }
}
