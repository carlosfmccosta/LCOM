#include "leaderboard_page.h"

extern leaderboard_t entries[MAX_TOP];

struct lb_page {
  sprite_t *option;
  text_t *text;
  sprite_t *digits;
  position_t *title_pos;
  void (*func)(void);
};

lb_page_t *create_lb_page(unsigned int h_res, unsigned int v_res, void (*func)(void)) {
  lb_page_t *lb_page = malloc(sizeof(lb_page_t));
  if (!lb_page) {
    return NULL;
  }

  // Create text object for title
  lb_page->text = create_text(v_res / 8, 0);
  if (!lb_page->text) {
    free(lb_page);
    return NULL;
  }

  sprite_t * txt = get_text_sprite(lb_page->text);

  // Center title horizontally
  unsigned int char_width = get_sprite_width(txt);
  unsigned int char_height = get_sprite_height(txt);

  position_t *title_pos = malloc(sizeof(position_t));
  if (!title_pos) {
    destroy_text(lb_page->text);
    free(lb_page);
    return NULL;
  }
  lb_page->title_pos->x = (h_res - char_width * 11) / 2;
  lb_page->title_pos->y = v_res / 8;

  // Create sprite for option
  xpm_map_t opt_xpms[1] = {menu_option_sel};
  lb_page->option = create_sprite(opt_xpms, 1, v_res / 8 + 10 * (char_height + 10), 0);
  if (!lb_page->option) {
    free(lb_page->title_pos);
    destroy_text(lb_page->text);
    free(lb_page);
    return NULL;
  }

  // Center option horizontally
  unsigned int option_width = get_sprite_width(lb_page->option);
  position_t *option_pos = get_sprite_pos(lb_page->option);
  option_pos->x = (h_res - option_width) / 2;

  xpm_map_t digits_map[10] = {zero, um, dois, tres, quatro, cinco, seis, sete, oito, nove};
  lb_page->digits = create_sprite(digits_map, 10, 0, 0);
  if (!lb_page->digits) {
    free(lb_page->title_pos);
    destroy_sprite(lb_page->option);
    destroy_text(lb_page->text);
    free(lb_page);
    return NULL;
  }

  lb_page->func = func;

  return lb_page;
}

void destroy_lb_page(lb_page_t *lb_page) {
  if (!lb_page){
    return;
  }
  if (lb_page->option){
    destroy_sprite(lb_page->option);
  }
  if (lb_page->text){
    destroy_text(lb_page->text);
  }
  if (lb_page->digits){
    destroy_sprite(lb_page->digits);
  }
  if (lb_page->title_pos) {
    free(lb_page->title_pos);
  }

  free(lb_page);
}

int draw_leaderboard(lb_page_t *lb_page) {
  //const char* title = "LEADERBOARD";
  //const char* opt = "BACK";
  //TODO
  return 0;
}

void (*get_lb_func(lb_page_t* lb_page))(void) {
  return lb_page->func;
}

sprite_t* get_lb_option(lb_page_t* lb_page) {
  return lb_page->option;
}
