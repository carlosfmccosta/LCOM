#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "wall.h"
#include "assets/enemy/walk.h"
//#include "assets/enemy/idle.h"
//#include "assets/enemy/shoot.h"

struct enemy;

typedef enum {
    E_WALK,
    E_SHOOT,
    E_IDLE
} enemy_action;

typedef struct enemy { 
    enemy_action act;
    sprite_t *walk;
    sprite_t *idle;
    sprite_t *shoot;
    int direction;
    bool active;      
} enemy_t;

#define ENEMY_SPEED 5
#define INITIAL_ENEMIES 1   //PARA TESTAR
#define ADD_ENEMIES 3
#define MAX_ENEMIES 150


enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);

void enemy_move(enemy_t *enemy, wall_array_t *wall_arr);
int enemy_draw(enemy_t *enemy);
int draw_enemy_sprite(sprite_t *sp); 

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);

sprite_t* get_enemy_sprite(enemy_t *enemy); //TODO

void set_enemy_act(enemy_t *enemy, enemy_action act);
void set_enemy_flip_on_shoot(enemy_t *enemy, bool flip);

int create_enemies(enemy_t** enemies, int start_x, int start_y, int num);
void move_enemies(enemy_t** enemy,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr);
int draw_enemies(enemy_t** enemy);
void destroy_enemies(enemy_t** enemy);

void set_enemy_pos(enemy_t *enemy, uint16_t x, uint16_t y);

#endif //_ENEMY_H_
