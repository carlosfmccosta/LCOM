#ifndef __MENU_ENTRY_H
#define __MENU_ENTRY_H

#include "model/sprite.h"
#include "text.h"

typedef struct {
  text_t* option;
  void (*func)();
} menu_entry_t;

#endif //__MENU_ENTRY_H
