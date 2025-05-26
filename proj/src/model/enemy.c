#include "enemy.h"
#include "player.h"
#include "../controller/video_gr/video_gr.h"

struct enemy {
    sprite_t *sprite;
    // int speed;
};

int enemies=0;

enemy_t* enemy_init(int16_t start_x, int16_t start_y) {
    xpm_map_t my_xpm = xpm;
    sprite_t* sp = create_sprite(my_xpm, start_x, start_y);
    if (sp == NULL) { /* Error Creating Sprite */ 
        return NULL;
    }

    enemy_t *enemy = (enemy_t*) malloc(sizeof(enemy_t));
    if (enemy == NULL) { /* Error Creating enemy */ 
        free(sp);
        return NULL;
    }

    enemy->sprite = sp;
    return enemy;
}

void destroy_enemy(enemy_t *enemy) {
    destroy_sprite(enemy->sprite);
    free(enemy);
}

void enemy_move(enemy_t *enemy) {
    int rd_x = (rand() % (3) + (-1)) * 5;
    int  rd_y = (rand() % (3) + (-1)) * 5;
    position_t *pos = get_sprite_pos(enemy->sprite);
    pos->x += (int16_t)rd_x;
    pos->y += (int16_t)rd_y;
}

int enemy_draw(const enemy_t *enemy) {
    if (draw_sprite(enemy->sprite)){
        return 1;
    }
    return 0; 
}

//Getters
uint16_t get_enemy_width(enemy_t *enemy) {
    return get_sprite_width(enemy->sprite);
}

uint16_t get_enemy_height(enemy_t *enemy) {
    return get_sprite_height(enemy->sprite);
}

position_t * get_enemy_pos(enemy_t *enemy) {
    return get_sprite_pos(enemy->sprite);
}

// Function to keep player within screen boundaries
void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height) {
    uint16_t width = get_enemy_width(enemy);
    uint16_t height = get_enemy_height(enemy);
    position_t *pos = get_enemy_pos(enemy);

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

#include "enemy.h"
#include "player.h"
#include "../controller/video_gr/video_gr.h"

int create_enemies(enemy_t** enemy, int start_x, int start_y, int num) {
  int spacing = 50;
  

  for (int i = 0; i < num; i++) {
    int x = start_x + (i * spacing);
    int y = start_y + (i * spacing);

    enemy[enemies] = enemy_init(x, y);
    if (enemy[enemies] == NULL) {
      for (int j = 0; j < enemies; j++) destroy_enemy(enemy[j]);
      printf("\x1b[0;31mError creating enemy %d\x1b[0m\n", i);
      return 1;
    }

    enemies++;
  }

  return 0;
}

void destroy_enemies(enemy_t** enemy) {
        for (int j = 0; j < enemies; j++) destroy_enemy(enemy[j]);
}

int draw_enemies(enemy_t** enemy){
    for (int j = 0; j < enemies; j++){
        if(enemy_draw(enemy[j])) return 1;
    }
    return 0;
}

void move_enemies(enemy_t** enemy,unsigned int screen_width, unsigned int screen_height) {
        for (int j = 0; j < enemies; j++) enemy_move(enemy[j]);
        for (int j = 0; j < enemies; j++) enemy_check_bounds(enemy[j], screen_width, screen_height);
}

