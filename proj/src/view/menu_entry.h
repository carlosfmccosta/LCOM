#ifndef __MENU_ENTRY_H
#define __MENU_ENTRY_H

#include "sprite.h"

typedef struct {
  text* option;
  sprite* bg;
  void (*func)();
} menu_entry_t;

#endif //__MENU_ENTRY_H