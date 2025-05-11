#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>
#include "controller/KBC/keyboard/keyboard.h"
#include "controller/KBC/mouse/mouse.h"
#include "controller/timer/timer.h"
#include "controller/video_gr/video_gr.h"
#include "model/sprite.h"

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/proj/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/proj/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int (proj_main_loop)(int argc, char *argv[]) {
    vg_init(0x115);
    
   
static xpm_row_t const xpm[] = {
  "32 13 4",
  "  0",
  "x 2",
  "o 14",
  "+ 4",
  "                                ",
  "              xxx               ",
  "            xxxxxxx             ",
  "         xxxxxx+xxxxxx          ",
  "      xxxxxxx+++++xxxxxxx       ",
  "    xxxxxxx+++++++++xxxxxxx     ",
  "    xxxxxxx+++++++++xxxxxxx     ",
  "      xxxxxxx+++++xxxxxxx       ",
  "         xxxxxx+xxxxxx          ",
  "          ooxxxxxxxoo           ",
  "       ooo           ooo        ",
  "     ooo               ooo      ",
  "   ooo                   ooo    "};





    
    sprite_t *sp = create_sprite((xpm_map_t) xpm, 5, 5);
    if (sp == NULL) {
        vg_exit();
        return 1;
    }
    
    if (draw_sprite(sp)) {
        destroy_sprite(sp);
        vg_exit();
        return 1;
    } 
        
    
    loop_keyboard();
    destroy_sprite(sp);
    vg_exit();
    return 0;
}
