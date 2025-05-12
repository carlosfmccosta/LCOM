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
  //Set Graphics Mode
  vg_init(0x105);
    
  static const char * xpm[] = {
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


  xpm_map_t my_xpm = xpm;
    
  sprite_t* sp = create_sprite(my_xpm, 10, 10);
  if (sp == NULL) { /* Error Creating Sprite */ 
    vg_exit();
    printf("\x1b[0;31mError creating Sprite!\x1b[0m");
    return 1;
  }
  
  if (draw_sprite(sp)) { /* Error Drawing Sprite */ 
    destroy_sprite(sp);
    vg_exit();
    printf("\x1b[0;31mError drawing Sprite!\x1b[0m\n");
    return 1;
  }  

  /* Interruptions */  
  int ipc_status;
  message msg;

  int size = 1;
  bool first = true;

  //timer
  u_int8_t bit_no = 2;
  int irq_set = BIT(bit_no);
  if (timer_subscribe_int(&bit_no)!=0) {
    destroy_sprite(sp);
    vg_exit();
    printf("\x1b[0;31mError usubscribing timer\x1b[0m\n");
    return 1;
  }

  //Keyboard
  u_int8_t bitno = 5;
  int irq_set_k = BIT(bitno);
  uint8_t bytes[2];
  if (kbd_subscribe_int(&bitno)!=0) {
    destroy_sprite(sp);
    vg_exit();
    printf("\x1b[0;31mError subscribing keyboard\x1b[0m\n");
    return 1;
  }

  while(get_scan_code() != ESC_KEY) {
    int r = driver_receive(ANY, &msg, &ipc_status);

    if (r != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    
    //receive notifications
    if(is_ipc_notify(ipc_status)) { /* received notification */
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:  /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            timer_int_handler();
          }
          if (msg.m_notify.interrupts & irq_set_k) {
            kbd_int_handler(); //call interrupt handler
            if (first) {
              bytes[0] = get_scan_code(); //store first byte
              //check if it is a 2 byte scan code
              size = kbd_code_size(get_scan_code());
              first = false;
            }
            if (size == 2 && !first) {
              bytes[1] = get_scan_code();
            } else {
              first = true;
            }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }

  if (kbd_unsubscribe_int() != 0 || timer_unsubscribe_int() != 0) {
    destroy_sprite(sp);
    vg_exit();
    printf("\x1b[0;31mError unsubscribing keyboard or timer\x1b[0m\n");
    return 1;
  }

  /* Clean up */
  destroy_sprite(sp);
  vg_exit();
  printf("\x1b[32mProgram Executed with success!\x1b[0m");
  return 0;
}
