#ifndef __WRITE_NAME_H
#define __WRITE_NAME_H

#include "model/sprite.h"
#include "text.h"
#include "assets/ui.h"

struct write_name;
typedef struct write_name write_name_t;

#define MAX_NAME_CHARS 10

write_name_t *create_write_name_page(const char *title, const char *cue, const char **options, void (**callbacks)(void), unsigned int size, unsigned h_res, unsigned v_res);
int draw_write_name_page(write_name_t *page);
void destroy_write_name_page(write_name_t *page);
char* get_player_name(write_name_t *page);
bool is_writing(write_name_t *page);
void set_page_writing(write_name_t *page, bool writing);
uint16_t get_page_title_y(const write_name_t *page);
sprite_t *get_page_option(write_name_t *page);
void (*get_page_callback(write_name_t *page, unsigned int opt))(void);
unsigned int get_page_size(write_name_t *page);
void set_page_opt(write_name_t *page, int opt);
unsigned int get_page_opt(write_name_t *page);
unsigned int get_name_lenght(const write_name_t *page);
void set_name_lenght(write_name_t *page, unsigned int len);
position_t *get_page_cur_pos(write_name_t *page);
text_t *get_page_text(write_name_t *page);

#endif //__WRITE_NAME_H
