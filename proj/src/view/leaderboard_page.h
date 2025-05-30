#ifndef __LB_PAGE
#define __LB_PAGE

#include "model/sprite.h"
#include "assets/numbers.h"
#include "text.h"
#include "leaderboard.h"

struct lb_page;
typedef struct lb_page lb_page_t;

lb_page_t *create_lb_page(uint16_t h_res, uint16_t v_res);
void destroy_lb_page(lb_page_t *lb_page);
int draw_leaderboard(lb_page_t *lb_page);

#endif
