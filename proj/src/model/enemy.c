#include "enemy.h"
#include <math.h>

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
    enemy->direction=0;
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
    int rd_x=0,rd_y=0;
    switch (enemy->direction)
    {
    case 0:
         rd_x = -1 * ENEMY_SPEED;
         rd_y = 0;
        break;
    case 1:
         rd_x = 0;
         rd_y = ENEMY_SPEED;
        break;
    case 2:
         rd_x = ENEMY_SPEED;
         rd_y = 0;
        break;
    case 3:
         rd_x = 0;
         rd_y = -1 *ENEMY_SPEED;
        break;
    default:
        break;
    }
    position_t *pos = get_sprite_pos(enemy->sprite);

    pos->x += (int16_t)rd_x;
    pos->y += (int16_t)rd_y;

    int dx = 0, dy = 0;
    if (collides_with_any_wall(enemy->sprite, wall_arr, &dx, &dy)) {
        pos->x = pos->x - dx;
        pos->y = pos->y - dy;
        enemy->direction=enemy->direction+1;
        if(enemy->direction>3) enemy->direction=0;
        enemy_move(enemy,wall_arr);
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

int create_enemies(enemy_t** enemy_arr, int num, wall_array_t *wall_arr, position_t* player_pos,unsigned vres,unsigned hres) {
    enemy_t* temp_enemy = enemy_init(0, 0);
    if (!temp_enemy) return 1;

    int enemy_width = get_enemy_width(temp_enemy);
    int enemy_height = get_enemy_height(temp_enemy);
    destroy_enemy(temp_enemy);

    int attempts = 0;
    int created = 0;

    while (created < num && attempts < 1000) {
        attempts++;

        int x = rand() % (hres - enemy_width);
        int y = rand() % (vres - enemy_height);

        enemy_t* temp = enemy_init(x, y);
        if (!temp) continue;

        int dx = 0, dy = 0;
        bool wall_collision = collides_with_any_wall(temp->sprite, wall_arr, &dx, &dy);
        if (wall_collision){
            destroy_enemy(temp);
            continue;
        } 

        // Distance from the player
        float dist = sqrtf((x - player_pos->x)*(x - player_pos->x) + (y - player_pos->y)*(y - player_pos->y));
        if (dist < SPAWN_DISTANCE) continue;

        // Shouldn't be drawn on top of another enemy
        bool enemy_collision = false;
        for (int i = 0; i < enemies; i++) {
            
            if (enemy_arr[i] == NULL) continue; 

            position_t *pos_i = get_enemy_pos(enemy_arr[i]);
            int w = get_enemy_width(enemy_arr[i]);
            int h = get_enemy_height(enemy_arr[i]);

            if (!(x + enemy_width <= pos_i->x || pos_i->x + w <= x ||
                  y + enemy_height <= pos_i->y || pos_i->y + h <= y)) {
                enemy_collision = true;
                break;
            }
        }
        if (enemy_collision){
            destroy_enemy(temp);
                continue;
        } 

        enemy_arr[enemies] = temp;

        if (enemy_arr[enemies] == NULL) {
            for (int j = 0; j < enemies; j++) destroy_enemy(enemy_arr[j]);
            return 1;
        }

        else if (enemy_arr[enemies] != NULL) {
            enemies++;
            created++;
        }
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

