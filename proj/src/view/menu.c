#include "menu.h"

struct menu {
  text_t* title;
  sprite_t* option;
  sprite_t* backgroud;
  menu_entry_t **entries;
  unsigned int curr;
  unsigned int size;
};

menu_t* create_menu(const char *title, unsigned int size, menu_entry_t **entries) {
    if (size <= 0 || !entries) {
      return NULL;
    }

    menu_t* menu = (menu_t *)malloc(sizeof(menu_t));
    if (!menu) {
      return NULL;
    }

    menu->title = strdup(title);
    if (!menu->title) {
      free(menu);
      return NULL;
    }

    menu->entries = (menu_entry_t **)malloc(sizeof(menu_entry_t *));
    if (!menu->entries) {
      free(menu->title);
      free(menu);
      return NULL;
    }

    menu->curr = 0;
    menu->size = size;

    for (unsigned int i = 0; i < size; i++) {
      menu->entries[i] = entries[i];
    }

    return menu;
}

void destroy_menu();
