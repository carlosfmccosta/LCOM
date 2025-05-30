#ifndef __TEXT_H
#define __TEXT_H

#include "model/sprite.h"
#include "assets/letters_big.h"
#include <ctype.h>

struct text;
typedef struct text text_t;

text_t *create_text(uint16_t x, uint16_t y);
void destroy_text(text_t* text);
int draw_text(text_t* text, const char* str);

sprite_t* get_text_sprite(text_t *text);

#endif //__TEXT_H
