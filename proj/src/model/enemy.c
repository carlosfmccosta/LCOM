#include "enemy.h"

int enemies = 0;

enemy_t* enemy_init(int16_t start_x, int16_t start_y) {
    xpm_map_t my_xpm[1] = {enemy_xpm};
    sprite_t* sp = create_sprite(my_xpm, 1, start_x, start_y);
    if (sp == NULL) { 
        return NULL;
    }

    enemy_t *enemy = (enemy_t*) malloc(sizeof(enemy_t));
    if (enemy == NULL) { 
        destroy_sprite(sp);
        return NULL;
    }

    enemy->sprite = sp;
    enemy->active = true;
    enemy->shoot_cooldown_timer = ENEMY_SHOOT_COOLDOWN_BASE_TICKS + (rand() % (ENEMY_SHOOT_COOLDOWN_RANDOM_TICKS * 2)) - ENEMY_SHOOT_COOLDOWN_RANDOM_TICKS;
    if (enemy->shoot_cooldown_timer < 30) enemy->shoot_cooldown_timer = 30;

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

void enemy_move(enemy_t *enemy, wall_array_t *wall_arr) {
    int rd_x = (rand() % (3) + (-1)) * 5;
    int  rd_y = (rand() % (3) + (-1)) * 5;
    position_t *pos = get_sprite_pos(enemy->sprite);

    //int16_t old_x = pos->x;
    //int16_t old_y = pos->y;

    pos->x += (int16_t)rd_x;
    pos->y += (int16_t)rd_y;

    int dx = 0, dy = 0;
    if (collides_with_any_wall(enemy->sprite, wall_arr, &dx, &dy)) {
        pos->x = pos->x - dx;
        pos->y = pos->y - dy;
    }
}

int enemy_draw(const enemy_t *enemy) {
    if (draw_sprite(enemy->sprite)){
        return 1;
    }
    return 0; 
}

//Getters
uint16_t get_enemy_width(enemy_t *enemy) {
    return get_sprite_width(enemy->sprite);
}

uint16_t get_enemy_height(enemy_t *enemy) {
    return get_sprite_height(enemy->sprite);
}

position_t * get_enemy_pos(enemy_t *enemy) {
    return get_sprite_pos(enemy->sprite);
}

// Function to keep player within screen boundaries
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
            enemy_move(enemy_arr[j], wall_arr);
            enemy_check_bounds(enemy_arr[j], screen_width, screen_height);
        }
    }
}

