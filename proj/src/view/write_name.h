#ifndef __WRITE_NAME_H
#define __WRITE_NAME_H

#include "text.h"

typedef struct {
  text_t *text;
  position_t *pos;
  char* name;
  char* title;
  char* cue;
} write_name_t;

write_name_t *create_name_page() {
  
}

#endif //__WRITE_NAME_H
