#include "enemy.h"

unsigned int delay = 0;

int enemies = 0;

enemy_t* enemy_init(int16_t start_x, int16_t start_y) {
    xpm_map_t my_xpm[1] = {enemy_xpm};
    sprite_t* sp = create_sprite(my_xpm, 1, start_x, start_y);
    if (sp == NULL) { /* Error Creating Sprite */ 
        return NULL;
    }

    enemy_t *enemy = (enemy_t*) malloc(sizeof(enemy_t));
    if (enemy == NULL) { /* Error Creating enemy */ 
        free(sp);
        return NULL;
    }

    enemy->sprite = sp;
    enemy->active = true;
    return enemy;
}

void destroy_enemy(enemy_t *enemy) {
    if (enemy != NULL) { 
        if (enemy->sprite != NULL) {
            destroy_sprite(enemy->sprite);
        }
        free(enemy);
    }
}

void enemy_move(enemy_t *enemy, int16_t dx, int16_t dy) {
    
    position_t *pos = get_enemy_pos(enemy);

    uint16_t x = pos->x, y = pos->y;
    set_enemy_pos(enemy, x + dx, y + dy);

    if (dx > 0 || dy > 0) {
        set_sprite_flip(enemy->idle, false);
        set_sprite_flip(enemy->walk, false);
    }
    else if (dx < 0 || dy < 0) {
        set_sprite_flip(enemy->idle, true);
        set_sprite_flip(enemy->walk, true);
    }

    set_enemy_act(enemy, A_WALK);
}

int enemy_draw(enemy_t *enemy) {
  delay++;
  if (enemy->act == A_IDLE) {
    return draw_enemy_sprite(enemy->idle);
  }
  else if (enemy->act == A_SHOOT) {
    unsigned int curr = get_sprite_curr(enemy->shoot);
    unsigned int size = get_sprite_size(enemy->shoot);
    if (size == curr) {
      enemy->act = A_IDLE;
      if (draw_sprite(enemy->idle)) {
        return 1;
      }
      set_sprite_curr(enemy->shoot, 0);
      delay++;
      return 0;
    }
    else {
      return draw_enemy_sprite(enemy->shoot);
    }
  }
  else if (enemy->act == A_WALK) {
    return draw_enemy_sprite(enemy->walk);
  }
  return 1;
}

int draw_enemy_sprite(sprite_t *sp) {
  if (delay >= 2) {
    if (draw_sprite_animate(sp)) {
      return 1;
    }
    delay = 0;
    return 0;
  }
  else {
    return draw_sprite(sp);
  }
}

//Getters
uint16_t get_enemy_width(enemy_t *enemy) {
  if (enemy->act == A_IDLE) {
    return get_sprite_width(enemy->idle);
  }
  else if (enemy->act == A_SHOOT) {
    return get_sprite_width(enemy->shoot);
  }
  else {
    return get_sprite_width(enemy->walk);
  }
}

uint16_t get_enemy_height(enemy_t *enemy) {
  if (enemy->act == A_IDLE) {
    return get_sprite_height(enemy->idle);
  }
  else if (enemy->act == A_SHOOT) {
    return get_sprite_height(enemy->shoot);
  }
  else {
    return get_sprite_height(enemy->walk);
  }
}

position_t *get_enemy_pos(enemy_t *enemy) {
  if (enemy->act == A_IDLE) {
    return get_sprite_pos(enemy->idle);
  }
  else if (enemy->act == A_SHOOT) {
    return get_sprite_pos(enemy->shoot);
  }
  else {
    return get_sprite_pos(enemy->walk);
  }
}

// Function to keep enemy within screen boundaries
void enemy_check_bounds(enemy_t *enemy, unsigned int screen_width, unsigned int screen_height) {
    uint16_t width = get_enemy_width(enemy);
    uint16_t height = get_enemy_height(enemy);
    position_t *pos = get_enemy_pos(enemy);

    if (pos->x < 0) {
        pos->x = 0;
    }
    if (pos->y < 0) {
        pos->y = 0;
    }
    if (pos->x + width > (int16_t)screen_width) {
        pos->x = screen_width - width;
    }
    if (pos->y + height > (int16_t)screen_height) {
        pos->y = screen_height - height;
    }
}

sprite_t *get_enemy_sprite(enemy_t *enemy) {
  if (enemy->act == A_IDLE) {
    return enemy->idle;
  }
  else if (enemy->act == A_SHOOT) {
    return enemy->shoot;
  }
  else {
    return enemy->walk;
  }
}

int create_enemies(enemy_t** enemy_arr, int start_x, int start_y, int num) {
  int spacing = 50;
  
  for (int i = 0; i < num; i++) {
    if (enemies >= MAX_ENEMIES) break; 

    int x = start_x + (i * spacing); 
    int y = start_y; 

    enemy_arr[enemies] = enemy_init(x, y); 
    if (enemy_arr[enemies] == NULL) {
      printf("\x1b[0;31mError creating enemy %d\x1b[0m\n", enemies);
      return 1; 
    }
    enemies++;
  }
  return 0;
}

void destroy_enemies(enemy_t** enemy_arr) {
    for (int j = 0; j < enemies; j++) { 
        if (enemy_arr[j] != NULL) {
            destroy_enemy(enemy_arr[j]);
            enemy_arr[j] = NULL; 
        }
    }
    enemies = 0; 
}

int draw_enemies(enemy_t** enemy_arr){
    for (int j = 0; j < enemies; j++){ 
        if(enemy_arr[j] != NULL && enemy_arr[j]->active) { 
            if(enemy_draw(enemy_arr[j])) return 1;
        }
    }
    return 0;
}

void move_enemies(enemy_t** enemy_arr,unsigned int screen_width, unsigned int screen_height, wall_array_t *wall_arr) {
    for (int j = 0; j < enemies; j++) { 
        if(enemy_arr[j] != NULL && enemy_arr[j]->active) { 
            struct enemy *enemy = enemy_arr[j];
            enemy_move(enemy, wall_arr);
            int dx = 0, dy = 0;
            enemy_check_bounds(enemy, screen_width, screen_height);
            if (collides_with_any_wall(get_enemy_sprite(enemy), &wall_arr, &dx, &dy)) {
                set_enemy_pos(enemy, get_enemy_pos(enemy)->x - dx, get_enemy_pos(enemy)->y - dy);
            }
        }
    }
}


void set_enemy_act(enemy_t *enemy, action act) {
  enemy->act = act;
}

void set_enemy_flip_on_shoot(enemy_t *enemy, bool flip) {
  set_sprite_flip(enemy->idle, flip);
  set_sprite_flip(enemy->shoot, flip);
}

void set_enemy_idle(enemy_t *enemy) {
  if (enemy->act == A_SHOOT) {
    unsigned int curr = get_sprite_curr(enemy->shoot);
    unsigned int size = get_sprite_size(enemy->shoot);
    if (size == curr) {
      enemy->act = A_IDLE;
      set_sprite_curr(enemy->shoot, 0);
    }
  }
  else if (enemy->act == A_WALK) {
    unsigned int curr = get_sprite_curr(enemy->walk);
    unsigned int size = get_sprite_size(enemy->walk);
    if (size == curr) {
      enemy->act = A_IDLE;
      set_sprite_curr(enemy->walk, 0);
    }
  }
}

void set_enemy_pos(enemy_t *enemy, uint16_t x, uint16_t y) {
  position_t *pw = get_sprite_pos(enemy->walk);
  pw->x = x;
  pw->y = y;

  position_t *ps = get_sprite_pos(enemy->shoot);
  ps->x = x;
  ps->y = y;

  position_t *pi = get_sprite_pos(enemy->idle);
  pi->x = x;
  pi->y = y;
}

