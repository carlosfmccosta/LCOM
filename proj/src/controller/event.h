#ifndef __EVENT_H
#define __EVENT_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "KBC/mouse/mouse.h"
#include "KBC/keyboard/keyboard.h"
#include "game.h"
#include "view/menu.h"
#include "controller/state.h"
#include "view/write_name.h"
#include "view/leaderboard_page.h"

typedef enum {
    EVENT_KEYBOARD,
    EVENT_MOUSE
} event_type;

typedef struct {
  event_type type;              /**< Keyboard key */
  struct packet * pack;         /**< Mouse key */
  struct key * k;               /**< Keyboard key */
  unsigned int prev_mouse_btn;  /**< Previous Mouse key pressed 1:rb 2:lb 3:mb 0:none */
}event_t;

event_t *new_mouse_event(struct packet *pack, unsigned int prev);
event_t *new_keyboard_event(struct key * k);
event_t *create_empty_event();

int handle_event_game(event_t * e, game_t *game,  sprite_t *cursor);
int handle_keyboard_event_game(event_t * e, player_t * player, wall_array_t wall_arr, enemy_t ** enemies_arr);
int handle_mouse_event_game(event_t * e, player_t * player, sprite_t * cursor, bullet_t* bullets[]);

int handle_event_menu(event_t * e, menu_t *menu, sprite_t *cursor);
int handle_keyboard_event_menu(event_t * e, menu_t *menu);
int handle_mouse_event_menu(event_t * e, menu_t *menu, sprite_t * cursor);

int handle_event_page(event_t * e, write_name_t *page, sprite_t *cursor);
int handle_keyboard_event_page(event_t * e, write_name_t *page, sprite_t *cursor);
int handle_mouse_event_page(event_t * e, write_name_t *page, sprite_t * cursor);

int handle_event_lb(event_t *e, lb_page_t * lb_page, sprite_t *cursor);
int handle_keyboard_event_lb(event_t *e, lb_page_t *lb_page);
int handle_mouse_event_lb(event_t *e, lb_page_t *lb_page, sprite_t *cursor);

#endif //__EVENT_H
