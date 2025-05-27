#include "player.h"

struct player {
    sprite_t *sprite;
    unsigned int health;
};

player_t* player_init(int16_t start_x, int16_t start_y) {
    xpm_map_t player_xpm[1] = {xpm};

    sprite_t* sp = create_sprite(player_xpm, 1, start_x, start_y);
    if (sp == NULL) { /* Error Creating Sprite */ 
        return NULL;
    }

    player_t *player = (player_t*) malloc(sizeof(player_t));
    if (player == NULL) { /* Error Creating player */ 
        free(sp);
        return NULL;
    }

    player->sprite = sp;
    player->health = 3;
    return player;
}

void destroy_player(player_t *player) {
    destroy_sprite(player->sprite);
    free(player);
}

void player_move(player_t *player, int16_t dx, int16_t dy) {
    position_t *pos = get_sprite_pos(player->sprite);
    pos->x += dx;
    pos->y += dy;
}

int player_draw(const player_t *player) {
    if (draw_sprite(player->sprite)){
        return 1;
    }
    return 0; 
}

//Getters
uint16_t get_player_width(player_t *player) {
    return get_sprite_width(player->sprite);
}

uint16_t get_player_height(player_t *player) {
    return get_sprite_height(player->sprite);
}

position_t * get_player_pos(player_t *player) {
    return get_sprite_pos(player->sprite);
}

unsigned int get_player_health(player_t *player) {
    return player->health;
}

// Function to keep player within screen boundaries
void player_check_bounds(player_t *player, unsigned int screen_width, unsigned int screen_height) {
    uint16_t width = get_player_width(player);
    uint16_t height = get_player_height(player);
    position_t *pos = get_player_pos(player);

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

sprite_t* get_player_sprite(player_t *player) {
    return player->sprite;
}
