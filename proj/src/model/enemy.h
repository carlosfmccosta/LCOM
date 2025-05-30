#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "player.h"
#include "wall.h"
#include "assets/enemy/walk.h"
#include "assets/enemy/idle.h"
#include "assets/enemy/shoot.h"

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
    bool active; 
    int shoot_cooldown_timer; // Ticks until next shot
    int direction; //0 is left,1 is down,2 is right and 3 is up     
} enemy_t;

#define ENEMY_SPEED 5
#define INITIAL_ENEMIES 5
#define ADD_ENEMIES 3
#define MAX_ENEMIES 150
#define SPAWN_DISTANCE 100
#define ENEMY_SHOOT_COOLDOWN_BASE_TICKS 180
#define ENEMY_SHOOT_COOLDOWN_RANDOM_TICKS 60

extern const char* enemy_xpm[];

enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);
void enemy_move(enemy_t *enemy, wall_array_t *wall_arr, player_t *player, enemy_t **enemy_arr);
int enemy_draw(enemy_t *enemy);
int draw_enemy_sprite(sprite_t *sp); 

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

int create_enemies(enemy_t** enemy_arr, int num, wall_array_t *wall_arr, position_t* player_pos,unsigned vres,unsigned hres);
void destroy_enemies(enemy_t** enemy_arr);
int draw_enemies(enemy_t** enemy_arr);
void move_enemies(enemy_t** enemy_arr,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr, player_t *player);

sprite_t* get_enemy_sprite(enemy_t *enemy); //TODO

void set_enemy_act(enemy_t *enemy, enemy_action act);
void set_enemy_flip_on_shoot(enemy_t *enemy, bool flip);

void set_enemy_pos(enemy_t *enemy, uint16_t x, uint16_t y);

#endif // _ENEMY_H_

