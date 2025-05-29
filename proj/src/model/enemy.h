#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "player.h"
#include "wall.h"    
#include "assets/enemy_sprite.h"

#define MAX_ENEMIES 10
#define INITIAL_ENEMIES 3
#define ADD_ENEMIES 1

#define ENEMY_SHOOT_COOLDOWN_BASE_TICKS 120 
#define ENEMY_SHOOT_COOLDOWN_RANDOM_TICKS 60  

extern const char* enemy_xpm[];

typedef struct {
    sprite_t *sprite;
    bool active;
    int shoot_cooldown_timer; // Ticks until next shot
} enemy_t;

enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);
void enemy_move(enemy_t *enemy, wall_array_t *wall_arr);
int enemy_draw(const enemy_t *enemy);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

int create_enemies(enemy_t** enemy_arr, int start_x, int start_y, int num);
void destroy_enemies(enemy_t** enemy_arr);
int draw_enemies(enemy_t** enemy_arr);
void move_enemies(enemy_t** enemy_arr,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr);

#endif // _ENEMY_H_
