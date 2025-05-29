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
void draw_menu(menu_t* menu);

#endif //__MENU_H
