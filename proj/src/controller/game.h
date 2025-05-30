#ifndef __GAME_H
#define __GAME_H

#include "assets/ammo.h"
#include "assets/cursor.h"
#include "view/draw_timer.h"
#include "view/health_bar.h"
#include <model/bullet.h>
#include <model/enemy.h>
#include <model/player.h>
#include <model/wall.h>
#include <queue.h>
#include "state.h"

struct s_game;
typedef struct s_game game_t;

bool check_collision(sprite_t *sp1, sprite_t *sp2);

game_t *create_game(unsigned v_res, unsigned h_res);
int timer_update_game(game_t *game, unsigned h_res, unsigned v_res, int counter);
int draw_game(game_t *game);
void timer_update_post_event_game(game_t *game);
void game_idle(game_t *game);
void destroy_game(game_t *game);
player_t *get_game_player(game_t *game);
wall_array_t get_game_wall_arr(game_t *game);
bullet_t ** get_game_bullets(game_t * game);
unsigned int get_game_score(game_t* game);
enemy_t **get_game_enemies(game_t *game);
#endif
