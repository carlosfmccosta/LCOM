#include "event.h"

int handle_event(event_t * e, player_t * player, wall_array_t wall_arr) {
  //Write logic to handle event
  if (e->type == EVENT_KEYBOARD) {
    handle_keyboard_event(e, player, wall_arr);
  }
  return 0;
}

int handle_keyboard_event(event_t * e, player_t * player, wall_array_t wall_arr) {
  uint8_t final_byte = e->k->size==2 ? e->k->bytes[1] : e->k->bytes[0];
  uint8_t key_code_for_state = final_byte & (~BREAK_CODE_BIT);

  int16_t dx = 0;
  int16_t dy = 0;

  switch (key_code_for_state) {
    case KEY_W: 
      printf("W\n");
      dy -= PLAYER_SPEED;
      break;
    case KEY_A: 
      printf("A\n");
      dx -= PLAYER_SPEED;
      break;
    case KEY_S: 
      printf("S\n");
      dy += PLAYER_SPEED;
      break;
    case KEY_D: 
      printf("D\n");
      dx += PLAYER_SPEED;
      break;
    default:
      break;
  }

  if (dx != 0 || dy != 0) {
    position_t *pos = get_player_pos(player);
    int16_t old_x = pos->x, old_y = pos->y;
    player_move(player, dx, dy);
    player_check_bounds(player, get_hres(), get_vres());
    if (collides_with_any_wall(get_player_sprite(player), &wall_arr)) {
        pos->x = old_x;
        pos->y = old_y;
}
  }
  return 0;
}

event_t *create_empty_event() {
  event_t *event = (event_t *)malloc(sizeof(event_t));
  if (event == NULL) {
    return NULL;
  }

  return event;
}


event_t *new_keyboard_event(struct key *k) {
    event_t *event = (event_t *)malloc(sizeof(event_t));
    if (!event) {
        return NULL;
    }
    event->type = EVENT_KEYBOARD;

    event->k = (struct key *)malloc(sizeof(struct key)); 
    if (!event->k) {
        free(event);
        return NULL;
    }
    *(event->k) = *k; 

    return event;
}

event_t *new_mouse_event(struct packet *pack) {
    event_t *event = (event_t *)malloc(sizeof(event_t));
    if (!event) {
        return NULL;
    }
    event->type = EVENT_MOUSE;

    event->pack = (struct packet *)malloc(sizeof(struct packet)); 
    if (!event->pack) {
        free(event);
        return NULL;
    }
    *(event->pack) = *pack; 

    return event;
}
