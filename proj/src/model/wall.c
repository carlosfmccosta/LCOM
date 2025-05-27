#include "wall.h"
#include "../controller/video_gr/video_gr.h"

struct wall {
    sprite_t *sprite;
};






wall_t* wall_init(int16_t start_x, int16_t start_y) {
    xpm_map_t my_xpm[1] = {wall_xpm};
    sprite_t* sp = create_sprite(my_xpm, 1, start_x, start_y);
    if (sp == NULL) { /* Error Creating Sprite */ 
        return NULL;
    }

    wall_t *wall = (wall_t*) malloc(sizeof(wall_t));
    if (wall == NULL) { /* Error Creating wall */ 
        destroy_sprite(sp);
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




const char *level1[] = {
"##############################################################################",                                                                             
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#               ###############                ###############               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               #                                            #               #",
"#               ###############                ###############               #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"#                                                                            #",
"##############################################################################"
};
const int LEVEL1_ROWS = sizeof(level1) / sizeof(level1[0]);

wall_array_t load_walls_from_array(const char **level, int rows, int tile_width, int tile_height) {
    int max_walls = rows * strlen(level[0]);
    wall_t **walls = malloc(max_walls * sizeof(wall_t*));
    int wall_count = 0;
    for (int y = 0; y < rows; ++y) {
        for (int x = 0; level[y][x] != '\0'; ++x) {
            if (level[y][x] == '#') {
                wall_t *wall = wall_init(x * tile_width, y * tile_height);
                if (wall) walls[wall_count++] = wall;
            }
        }
    }
    return (wall_array_t){walls, wall_count};
}
