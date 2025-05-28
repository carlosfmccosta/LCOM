#include "event.h"

extern int reload_timer_ticks;

int handle_event(event_t * e, player_t * player, wall_array_t wall_arr, sprite_t * cursor, bullet_t* bullets[]) {
  //Write logic to handle event
  if (e->type == EVENT_KEYBOARD) {
    handle_keyboard_event(e, player, wall_arr);
  } else if (e->type == EVENT_MOUSE) {
    handle_mouse_event(e, player, cursor, bullets);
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
      dy -= PLAYER_SPEED;
      break;
    case KEY_A: 
      dx -= PLAYER_SPEED;
      break;
    case KEY_S: 
      dy += PLAYER_SPEED;
      break;
    case KEY_D: 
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

int handle_mouse_event(event_t * e, player_t * player, sprite_t * cursor, bullet_t* bullets[]) {
  struct packet* pack = e->pack;
  bool lb_current = pack->lb;
  bool rb_current = pack->rb;

  bool mouse_left_button_previously_pressed = (e->prev_mouse_btn == 2);
  bool mouse_right_button_previously_pressed = (e->prev_mouse_btn == 1);

  //Player
  bool is_reloading = get_player_is_reloading(player);
  unsigned int current_ammo_in_magazine = get_player_current_ammo_in_magazine(player);

  //Cursor
  position_t * cursor_pos = get_sprite_pos(cursor);
  uint16_t c_width = get_sprite_width(cursor);
  uint16_t c_height = get_sprite_height(cursor);

  // --- BULLET FIRING LOGIC (LEFT CLICK) ---
  if (lb_current && !mouse_left_button_previously_pressed) {
      if (current_ammo_in_magazine > 0 && !is_reloading) {
          for (int i = 0; i < MAX_BULLETS; ++i) {
              if (bullets[i] == NULL) { // Find an empty slot for a new bullet
                  position_t *player_pos = get_player_pos(player);
                  uint16_t player_width = get_player_width(player);
                  uint16_t player_height = get_player_height(player);
                  
                  int16_t bullet_start_x = player_pos->x + player_width / 2;
                  int16_t bullet_start_y = player_pos->y + player_height / 2;
                  
                  int16_t bullet_target_x = cursor_pos->x + c_width / 2;
                  int16_t bullet_target_y = cursor_pos->y + c_height / 2;

                  bullets[i] = bullet_init(bullet_start_x, bullet_start_y, bullet_target_x, bullet_target_y);
                  set_player_current_ammo_in_magazine(player, current_ammo_in_magazine-1);
                  break; 
              }
          }
      } else if (current_ammo_in_magazine == 0 && !is_reloading) {
      }
  }
  // --- END BULLET FIRING LOGIC ---

  // --- RELOAD LOGIC (RIGHT CLICK) ---
  if (rb_current && !mouse_right_button_previously_pressed) {
      if (!is_reloading && current_ammo_in_magazine < MAX_AMMO_IN_MAGAZINE) {
          set_player_is_reloading(player, true);
          reload_timer_ticks = 0; 
      }
  }
  // --- END RELOAD LOGIC ---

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

event_t *new_mouse_event(struct packet *pack, unsigned int prev) {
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
    event->prev_mouse_btn = prev;

    return event;
}
