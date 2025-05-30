#ifndef _ENEMY_H_
#define _ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
#include "sprite.h"
#include "player.h"
#include "wall.h"    
#include "assets/enemy_sprite.h"

#define ENEMY_SPEED 5
#define INITIAL_ENEMIES 5
#define ADD_ENEMIES 3
#define MAX_ENEMIES 150
#define SPAWN_DISTANCE 100
#define ENEMY_SHOOT_COOLDOWN_BASE_TICKS 120 
#define ENEMY_SHOOT_COOLDOWN_RANDOM_TICKS 60  

extern const char* enemy_xpm[];

typedef struct {
    sprite_t *sprite;
    bool active;
    int shoot_cooldown_timer; // Ticks until next shot
    int direction; //0 is left,1 is down,2 is right and 3 is up
} enemy_t;


enemy_t* enemy_init(int16_t start_x, int16_t start_y);
void destroy_enemy(enemy_t *enemy);
void enemy_move(enemy_t *enemy, wall_array_t *wall_arr);
int enemy_draw(const enemy_t *enemy);

uint16_t get_enemy_width(enemy_t *enemy);
uint16_t get_enemy_height(enemy_t *enemy);
position_t * get_enemy_pos(enemy_t *enemy);

void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height);

int create_enemies(enemy_t** enemy_arr, int num, wall_array_t *wall_arr, position_t* player_pos,unsigned vres,unsigned hres);
void destroy_enemies(enemy_t** enemy_arr);
int draw_enemies(enemy_t** enemy_arr);
void move_enemies(enemy_t** enemy_arr,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr);

#endif // _ENEMY_H_
