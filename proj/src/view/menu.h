#ifndef __MENU_H
#define __MENU_H

#include "model/sprite.h"
#include "text.h"
#include "assets/ui.h"

/**
 * @brief Represents a menu with a title, options, and corresponding actions.
 */
struct menu;
typedef struct menu menu_t;

menu_t* create_menu(const char *title_str, const char **options, void (**func)(void), unsigned int size, uint16_t h_res, uint16_t v_res);
void change_menu_opt(menu_t * menu, unsigned int opt);
void destroy_menu(menu_t *menu);
int draw_menu(menu_t* menu);
unsigned int get_menu_opt(menu_t* menu);
void set_menu_opt(menu_t* menu, unsigned int opt);
unsigned int get_menu_size(menu_t* menu);
void (*get_menu_callback(menu_t *menu, unsigned int opt))(void);
sprite_t* get_menu_option(menu_t *menu);
uint16_t get_menu_x_pos(menu_t *menu);
uint16_t get_menu_opt_vertical_offset(menu_t *menu);
uint16_t get_menu_title_y(const menu_t* menu);

#endif //__MENU_H
