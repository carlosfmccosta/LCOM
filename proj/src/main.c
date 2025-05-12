#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>
#include "controller/KBC/keyboard/keyboard.h"
#include "controller/KBC/mouse/mouse.h"
#include "controller/timer/timer.h"
#include "controller/video_gr/video_gr.h"
#include "model/player.h"
#include "queue.h"
#include "controller/event.h"

// Any header files included below this line should have been created by you
static bool w_pressed = false;
static bool a_pressed = false;
static bool s_pressed = false;
static bool d_pressed = false;
static bool game_running = true; 
const int player_speed = 5; 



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

int cleanup() {
  int status = 0; //Stores info about errors

  vg_exit();

  if (kbd_unsubscribe_int() != 0) {
    printf("\x1b[0;31mError unsubscribing keyboard.\x1b[0m\n");
    status = 1;
  }

  if (timer_unsubscribe_int() != 0) {
    printf("\x1b[0;31mError unsubscribing timer.\x1b[0m\n");
    status = 1;
  }

  if (mouse_unsubscribe_int() != 0) {
    printf("\x1b[0;31mError unsubscribing mouse.\x1b[0m\n");
    status = 1;
  }

  if (mouse_disable_data_reporting() != 0) {
    printf("\x1b[0;31mError disabling mouse.\x1b[0m\n");
    status = 1;
  }

  return status;
}

int (proj_main_loop)(int argc, char *argv[]) {
  //Set Graphics Mode
  vg_init(0x105);

  //Create an event queue
  queue_t *q = new_queue(3, sizeof(event_t*));
  unsigned h_res = 800;
  unsigned v_res = 800;

  //Create and draw player att center
  player_t * player = player_init(h_res/2, v_res/2);
  if (player == NULL) {
    vg_exit();
    printf("\x1b[0;31mError creating player\x1b[0m\n");
    return 1;
  }

  if (player_draw(player)) {
    vg_exit();
    printf("\x1b[0;31mError drawing player\x1b[0m\n");
    return 1;
  }

  /* Interruptions */  
  int ipc_status;
  message msg;

  //timer
  u_int8_t bit_no = 2;
  int irq_set_t = BIT(bit_no);
  if (timer_subscribe_int(&bit_no)!=0) {
    cleanup();
    printf("\x1b[0;31mError usubscribing timer\x1b[0m\n");
    return 1;
  }

  //Keyboard
  u_int8_t bitno = 5;
  int irq_set_k = BIT(bitno);
  //bool first = true;
  struct key k;
  if (kbd_subscribe_int(&bitno)!=0) {
    cleanup();
    printf("\x1b[0;31mError subscribing keyboard\x1b[0m\n");
    return 1;
  }

  //Mouse
  uint8_t bit_no_mouse = 3;
  if (mouse_nable_data_reporting() != 0) {
    cleanup();
    printf("\x1b[0;31mError failed to enable mouse data reporting.\x1b[0m\n");
    return 1;
  }
  int irq_set_m = BIT(bit_no_mouse);
  if (mouse_subscribe_int(&bit_no_mouse)) {
    cleanup();
    printf("\x1b[0;31mError subscribing mouse.\x1b[0m\n");
    return 1;
  }


  while(game_running) {
    int r = driver_receive(ANY, &msg, &ipc_status);

    if (r != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    
    //receive notifications
    if(is_ipc_notify(ipc_status)) { /* received notification */
      switch(_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:  /* hardware interrupt notification */
          //TIMER
          if (msg.m_notify.interrupts & irq_set_t) {
            timer_int_handler(); // Increment timer counter

            while(is_not_empty_queue(q)) {
              event_t *e = create_empty_event();
              if (e == NULL || get_queue(q, e)) {
                 // Handle error or break/continue
                 printf("Error handling queue\n");
                 if (e) free(e); // Free if allocated but get failed
                 break;
              } else {
                handle_event(e); // Process mouse events etc.
                free(e); // Free the event container after handling
              }
            }
            int16_t dx = 0;
            int16_t dy = 0;

            if (w_pressed) dy -= player_speed;
            if (s_pressed) dy += player_speed;
            if (a_pressed) dx -= player_speed;
            if (d_pressed) dx += player_speed;

            if (dx != 0 || dy != 0) {
                player_move(player, dx, dy);
                player_check_bounds(player, h_res, v_res);
            }
            vg_fill(0); 
            player_draw(player); 
            // vg_draw_other_elements(); // Draw background, UI, enemies etc. here

            vg_copy_buffer(); // Update the screen
          }

          //KEYBOARD
          if (msg.m_notify.interrupts & irq_set_k) {
            kbd_int_handler(); // Read scancode byte
            uint8_t current_scancode_byte = get_scan_code();

            if (current_scancode_byte == 0) continue; // Error reading

            if (kbd_code_size(current_scancode_byte) == 2) {
                k.bytes[0] = current_scancode_byte;
                k.size = 2; // Expecting second byte
            } else {
                uint8_t final_byte = current_scancode_byte; // The actual byte received (make or break)

                if (k.size == 2) { // This is the second byte of a 2-byte code
                    k.bytes[1] = current_scancode_byte;
                    
                } else { 
                    k.bytes[0] = current_scancode_byte;
                    k.size = 1;
                }

                bool is_make = kbd_code_make(final_byte);
                uint8_t key_code_for_state = final_byte & ~BREAK_CODE_BIT;

                if (final_byte == ESC_KEY) { 
                    printf("ESC Break code (0x81) received! Setting game_running to false.\n");
                    game_running = false;
                } else {
                    switch (key_code_for_state) { // Use make-code equivalent for WASD checks
                        case KEY_W: 
                            w_pressed = is_make;
                            break;
                        case KEY_A: 
                            a_pressed = is_make;
                            break;
                        case KEY_S: 
                            s_pressed = is_make;
                            break;
                        case KEY_D: 
                            d_pressed = is_make;
                            break;
                        default:
                            break;
                    }
                }

                k.size = 0;
                k.bytes[0] = 0;
                k.bytes[1] = 0;
            }
          }

          //MOUSE
          if (msg.m_notify.interrupts & irq_set_m) {
            mouse_ih();
            event_t *e = new_mouse_event(get_mouse_packet());
              if (e != NULL) {
                put_queue(q, e);
              } else {
                //FAILED TO CREATE EVENT
                //?????????????
              }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }

  /* Cleanup */
  destroy_player(player);
  if (cleanup()) {
    printf("\x1b[0;31mProgram execution Failed\x1b[0m\n");
    return 1;
  }
  
  printf("\x1b[32mProgram executed with success!\x1b[0m");
  return 0;
}
