#include "enemy.h"

unsigned int e_delay = 0;

int enemies = 0;

enemy_t* enemy_init(int16_t start_x, int16_t start_y) {
    xpm_map_t walk_xpm[10] = {e_walk1, e_walk2, e_walk3, e_walk4, e_walk5, e_walk6, e_walk7, e_walk8, e_walk9, e_walk10};

    sprite_t *walk = create_sprite(walk_xpm, 10, start_x, start_y);
    if (walk == NULL) { /* Error Creating Sprite */
        return NULL;
    }

    // Create Idle
    /*
    xpm_map_t idle_xpm[7] = {idle1, idle2, idle3, idle4, idle5, idle6, idle7};

    sprite_t *idle = create_sprite(idle_xpm, 7, start_x, start_y);
    if (idle == NULL) {
        free(walk);
        return NULL;
    }

    // Create Shoot
    xpm_map_t shoot_xpm[12] = {shoot1, shoot2, shoot3, shoot4, shoot5, shoot6, shoot7, shoot8, shoot9, shoot10, shoot11, shoot12};

    sprite_t *shoot = create_sprite(shoot_xpm, 12, start_x, start_y);
    if (idle == NULL) {
        free(walk);
        free(idle);
        return NULL;
    }
    */

    enemy_t *enemy = (enemy_t*) malloc(sizeof(enemy_t));
    if (enemy == NULL) { /* Error Creating enemy */ 
        free(walk);
        //free(idle);
        //free(shoot);
        return NULL;
    }

    enemy->active = true;
    enemy->walk = walk;
    //enemy->idle = idle;
    //enemy->shoot = shoot;
    enemy->act = E_WALK;//E_IDLE;
    enemy->direction = 0; // Start moving left

    return enemy;
}

void destroy_enemy(enemy_t *enemy) {
    if (enemy) { 
        destroy_sprite(enemy->walk);
        destroy_sprite(enemy->idle);
        destroy_sprite(enemy->shoot);
        free(enemy);
    }
}

void enemy_move(enemy_t *enemy, wall_array_t *wall_arr) {

  int rd_x = (rand() % (3) + (-1)) * 5;
  int  rd_y = (rand() % (3) + (-1)) * 5;
  position_t *pos = get_sprite_pos(get_enemy_sprite(enemy));

  if (rd_x > 0 || rd_y > 0) {
    set_sprite_flip(enemy->idle, false);
    set_sprite_flip(enemy->walk, false);
  }
  else if (rd_x < 0 || rd_y < 0) {
    set_sprite_flip(enemy->idle, true);
    set_sprite_flip(enemy->walk, true);
  }

  //int16_t old_x = pos->x;
  //int16_t old_y = pos->y;

  pos->x += (int16_t)rd_x;
  pos->y += (int16_t)rd_y;

  int dx = 0, dy = 0;
  if (collides_with_any_wall(get_enemy_sprite(enemy), wall_arr, &dx, &dy)) {
      pos->x = pos->x - dx;
      pos->y = pos->y - dy;
  }


}

int enemy_draw(enemy_t *enemy) {
  e_delay++;
  /*
  if (enemy->act == E_IDLE) {
    return draw_enemy_sprite(enemy->idle);
  }
  else if (enemy->act == E_SHOOT) {
    unsigned int curr = get_sprite_curr(enemy->shoot);
    unsigned int size = get_sprite_size(enemy->shoot);
    if (size == curr) {
      enemy->act = E_IDLE;
      if (draw_sprite(enemy->idle)) {
        return 1;
      }
      set_sprite_curr(enemy->shoot, 0);
      //e_delay++;
      return 0;
    }
    else {
      return draw_enemy_sprite(enemy->shoot);
    }
  }
  else*/ if (enemy->act == E_WALK) {
    return draw_enemy_sprite(enemy->walk);
  }
  return 1;
}

int draw_enemy_sprite(sprite_t *sp) {
  if (e_delay >= 2) {
    if (draw_sprite_animate(sp)) {
      return 1;
    }
    e_delay = 0;
    return 0;
  }
  else {
    return draw_sprite(sp);
  }
}

//Getters
uint16_t get_enemy_width(enemy_t *enemy) {
  if (enemy->act == E_IDLE) {
    return get_sprite_width(enemy->idle);
  }
  else if (enemy->act == E_SHOOT) {
    return get_sprite_width(enemy->shoot);
  }
  else {
    return get_sprite_width(enemy->walk);
  }
}

uint16_t get_enemy_height(enemy_t *enemy) {
  if (enemy->act == E_IDLE) {
    return get_sprite_height(enemy->idle);
  }
  else if (enemy->act == E_SHOOT) {
    return get_sprite_height(enemy->shoot);
  }
  else {
    return get_sprite_height(enemy->walk);
  }
}

position_t *get_enemy_pos(enemy_t *enemy) {
  if (enemy->act == E_IDLE) {
    return get_sprite_pos(enemy->idle);
  }
  else if (enemy->act == E_SHOOT) {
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
  if (enemy->act == E_IDLE) {
    return enemy->idle;
  }
  else if (enemy->act == E_SHOOT) {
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
        }
    }
}


void set_enemy_act(enemy_t *enemy, enemy_action act) {
  enemy->act = act;
}

void set_enemy_flip_on_shoot(enemy_t *enemy, bool flip) {
  set_sprite_flip(enemy->idle, flip);
  set_sprite_flip(enemy->shoot, flip);
}

void set_enemy_idle(enemy_t *enemy) {
  if (enemy->act == E_SHOOT) {
    unsigned int curr = get_sprite_curr(enemy->shoot);
    unsigned int size = get_sprite_size(enemy->shoot);
    if (size == curr) {
      enemy->act = E_IDLE;
      set_sprite_curr(enemy->shoot, 0);
    }
  }
  else if (enemy->act == E_WALK) {
    unsigned int curr = get_sprite_curr(enemy->walk);
    unsigned int size = get_sprite_size(enemy->walk);
    if (size == curr) {
      enemy->act = E_IDLE;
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

