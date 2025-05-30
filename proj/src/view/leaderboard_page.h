#ifndef __LB_PAGE
#define __LB_PAGE

#include "model/sprite.h"
#include "assets/numbers.h"
#include "text.h"
#include "leaderboard.h"

struct lb_page;
typedef struct lb_page lb_page_t;

lb_page_t *create_lb_page(unsigned int h_res, unsigned int v_res, void (*func)(void));
void destroy_lb_page(lb_page_t *lb_page);
int draw_leaderboard(lb_page_t *lb_page);
void (*get_lb_func(lb_page_t* lb_page))(void);
sprite_t* get_lb_option(lb_page_t* lb_page);

#endif //__LB_PAGE
