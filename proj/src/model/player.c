#include "player.h"
#include "../controller/video_gr/video_gr.h"

void player_init(Player *player, int16_t start_x, int16_t start_y, uint16_t width, uint16_t height, uint32_t color) {
    player->x = start_x;
    player->y = start_y;
    player->width = width;
    player->height = height;
    player->color = color;
}

void player_move(Player *player, int16_t dx, int16_t dy) {
    player->x += dx;
    player->y += dy;
}

void player_draw(const Player *player) {
    vg_draw_rectangle(player->x, player->y, player->width, player->height, player->color);
}

// Function to keep player within screen boundaries
void player_check_bounds(Player *player, unsigned int screen_width, unsigned int screen_height) {
    if (player->x < 0) {
        player->x = 0;
    }
    if (player->y < 0) {
        player->y = 0;
    }
    if (player->x + player->width > (int16_t)screen_width) {
        player->x = screen_width - player->width;
    }
    if (player->y + player->height > (int16_t)screen_height) {
        player->y = screen_height - player->height;
    }
}
