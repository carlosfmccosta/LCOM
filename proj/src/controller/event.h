#ifndef __EVENT_H
#define __EVENT_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "KBC/mouse/mouse.h"
#include "KBC/keyboard/keyboard.h"
#include <model/player.h>
#include <model/wall.h>
#include <model/bullet.h>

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

int handle_event(event_t * e, player_t * player, wall_array_t wall_arr, sprite_t * cursor, bullet_t* bullets[]);
int handle_keyboard_event(event_t * e, player_t * player, wall_array_t wall_arr);

int handle_mouse_event(event_t * e, player_t * player, sprite_t * cursor, bullet_t* bullets[]);

#endif //__EVENT_H
