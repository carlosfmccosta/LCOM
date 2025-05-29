#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "wall.h"
#include "assets/enemy_sprite.h"

struct enemy;
typedef struct enemy { 
    action act;
    sprite_t *walk;
    sprite_t *idle;
    sprite_t *shoot;
    bool active;      
} enemy_t;

#define ENEMY_SPEED 5
#define INITIAL_ENEMIES 5
#define ADD_ENEMIES 3
#define MAX_ENEMIES 150

typedef enum {
    A_WALK,
    A_SHOOT,
    A_IDLE
} action;

enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);

void enemy_move(enemy_t *enemy, int16_t dx, int16_t dy);
int enemy_draw(const enemy_t *enemy);
int draw_enemy_sprite(sprite_t *sp); 

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);

sprite_t* get_enemy_sprite(enemy_t *enemy); //TODO

void set_enemy_act(enemy_t *enemy, action act);
void set_enemy_flip_on_shoot(enemy_t *enemy, bool flip);

int create_enemies(enemy_t** enemies, int start_x, int start_y, int num);
void move_enemies(enemy_t** enemy,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr);
int draw_enemies(enemy_t** enemy);
void destroy_enemies(enemy_t** enemy);

void set_enemy_pos(enemy_t *enemy, uint16_t x, uint16_t y);

#endif //_ENEMY_H_
