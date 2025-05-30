#ifndef __WRITE_NAME_H
#define __WRITE_NAME_H

#include "model/sprite.h"
#include "text.h"
#include "assets/ui.h"

struct write_name;
typedef struct write_name write_name_t;

#define MAX_NAME_CHARS 25

write_name_t *create_write_name_page(const char *title, const char *cue, const char **options, void (**callbacks)(void), unsigned int size, unsigned h_res, unsigned v_res);
int draw_write_name_page(write_name_t *page);
void destroy_write_name_page(write_name_t *page);
char* get_player_name(write_name_t *page);


#endif //__WRITE_NAME_H
