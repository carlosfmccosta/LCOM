#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>

// Drivers
#include <controller/KBC/keyboard/keyboard.h>
#include <controller/KBC/mouse/mouse.h>
#include <controller/timer/timer.h>
#include <controller/video_gr/video_gr.h>

// Others
#include "controller/game.h"
#include <controller/event.h>
#include <queue.h>

// Global vars
extern int counter;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/grupo_2leic13_3/proj/src/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/grupo_2leic13_3/proj/src/output.txt");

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
  int status = 0; // Stores info about errors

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

int(proj_main_loop)(int argc, char *argv[]) {
  // Set Graphics Mode
  vg_init(0x105);

  // Create an event queue
  queue_t *q = new_queue(10, sizeof(event_t));

  // Dimensions of screen
  unsigned h_res = get_hres();
  unsigned v_res = get_vres();

  printf("\x1b[32mResolution: %ux%u\x1b[0m\n", h_res, v_res);

  uint8_t *background_buffer = malloc(get_vram_size());
  if (!background_buffer) {
    vg_exit();
    printf("\x1b[0;31mFailed to allocate background buffer\x1b[0m\n");
    return 1;
  }
  memcpy(background_buffer, get_back_buffer(), get_vram_size());

  //Create game
  game_t *game = create_game(v_res, h_res);
  if (!game) {
    vg_exit();
    printf("\x1b[0;31mFailed to create game\x1b[0m\n");
  }

  extern int num_byte; // num_byte from mouse.c

  /* Interruptions */
  int ipc_status;
  message msg;
  uint8_t bit_no_timer = 2;
  int irq_set_t = BIT(bit_no_timer);
  if (timer_subscribe_int(&bit_no_timer) != 0) {
    printf("\x1b[0;31mError subscribing timer\x1b[0m\n"); // Corrected typo
    return 1;
  }

  // Keyboard
  uint8_t bit_no_kbd = 5;
  int irq_set_k = BIT(bit_no_kbd);
  struct key k;
  k.size = 0;
  k.bytes[0] = 0;
  k.bytes[1] = 0;
  uint8_t current_scancode_byte = 0;
  if (kbd_subscribe_int(&bit_no_kbd) != 0) {
    // cleanup();
    printf("\x1b[0;31mError subscribing keyboard\x1b[0m\n");
    return 1;
  }

  // Mouse
  uint8_t bit_no_mouse = 3;
  unsigned int prev_btn = 0;
  if (mouse_nable_data_reporting() != 0) {
    // cleanup();
    printf("\x1b[0;31mError failed to enable mouse data reporting.\x1b[0m\n");
    return 1;
  }
  int irq_set_m = BIT(bit_no_mouse);
  if (mouse_subscribe_int(&bit_no_mouse)) {
    // cleanup();
    printf("\x1b[0;31mError subscribing mouse.\x1b[0m\n");
    return 1;
  }

  uint8_t kbd_scancode_bytes[2];
  int kbd_scancode_idx = 0;

  while (current_scancode_byte != ESC_KEY) {
    int r = driver_receive(ANY, &msg, &ipc_status);

    if (r != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }

    // receive notifications
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: /* hardware interrupt notification */
          // TIMER
          if (msg.m_notify.interrupts & irq_set_t) {
            timer_int_handler(); // Increment timer counter

            if (timer_update_game(game, h_res, v_res, counter)) {
              destroy_game(game);
              cleanup();
              return 1;
            }

            // --- EVENT HANDLING LOGIC ---
            while (is_not_empty_queue(q)) {
              event_t dequeued_event;
              if (get_queue(q, &dequeued_event) == 0) { // Check return value of get_queue
                handle_event(&dequeued_event, game);
                if (dequeued_event.k) {
                  free(dequeued_event.k);
                }
                if (dequeued_event.pack) {
                  free(dequeued_event.pack);
                }
              }
              else {
                break;
              }
            }

            if (is_empty_queue(q)) { // Nothing Pressed/Moved
              game_idle(game);
            }
            // --- END EVENT HANDLING LOGIC ---

            timer_update_post_event_game(game);

            // --- DRAWING PHASE ---
            vg_fill(0);

            //Walls?
            memcpy(get_back_buffer(), background_buffer, get_vram_size());

            if (draw_game(game)) {
              destroy_game(game);
              cleanup();
              return 1;
            }
            vg_copy_buffer();
          } // End of Timer interrupt

          // KEYBOARD INTERRUPT
          if (msg.m_notify.interrupts & irq_set_k) {
            kbd_int_handler(); // Read scancode byte
            uint8_t read_byte = get_scan_code();
            current_scancode_byte = read_byte;

            if (read_byte == 0)
              continue;

            if (kbd_scancode_idx == 0) {
              kbd_scancode_bytes[0] = read_byte;
              if (read_byte == FIRST_BYTE_SCANCODE) {
                kbd_scancode_idx = 1;
              }
              else {
                k.bytes[0] = kbd_scancode_bytes[0];
                k.bytes[1] = 0;
                k.size = 1;
                kbd_scancode_idx = 0;

                event_t *e = new_keyboard_event(&k);
                if (e) {
                  if (put_queue(q, e) != 0) {
                    if (e->k) {
                      free(e->k);
                      free(e);
                    }
                  }
                }
              }
            }
            else {
              kbd_scancode_bytes[1] = read_byte;
              k.bytes[0] = kbd_scancode_bytes[0];
              k.bytes[1] = kbd_scancode_bytes[1];
              k.size = 2;
              kbd_scancode_idx = 0;

              // Qeueu Keyboard Event
              event_t *e = new_keyboard_event(&k);
              if (e) {
                if (put_queue(q, e) != 0) {
                  if (e->k) {
                    free(e->k);
                    free(e);
                  }
                }
              }
            }
          }

          // MOUSE INTERRUPT
          if (msg.m_notify.interrupts & irq_set_m) {
            mouse_ih();
            if (num_byte == 3) {
              struct packet current_mouse_pack = get_mouse_packet();
              num_byte = 0; // Reset for next packet

              sprite_t *cursor_sprite = get_game_cursor(game);
              position_t *cursor_pos = get_sprite_pos(cursor_sprite);

              // Update cursor position
              cursor_pos->x += current_mouse_pack.delta_x;
              cursor_pos->y -= current_mouse_pack.delta_y;

              // Cursor boundary checks
              uint16_t c_width = get_sprite_width(cursor_sprite);
              uint16_t c_height = get_sprite_height(cursor_sprite);
              if (cursor_pos->x < 0)
                cursor_pos->x = 0;
              if (cursor_pos->y < 0)
                cursor_pos->y = 0;
              if ((unsigned) cursor_pos->x + c_width > h_res)
                cursor_pos->x = h_res - c_width;
              if ((unsigned) cursor_pos->y + c_height > v_res)
                cursor_pos->y = v_res - c_height;

              // Queue mouse event (if needed for other things)
              event_t *e = new_mouse_event(&current_mouse_pack, prev_btn);
              if (e) {
                if (put_queue(q, e) != 0) {
                  if (e->pack) {
                    free(e->pack);
                    free(e);
                  }
                }
              }

              // Set new previous
              if (current_mouse_pack.lb) {
                prev_btn = 2;
              }
              else if (current_mouse_pack.rb) {
                prev_btn = 1;
              }
              else if (current_mouse_pack.mb) {
                prev_btn = 3;
              }
              else {
                prev_btn = 0;
              }
            }
          } // End Mouse Interrupt
          break; // End of HARDWARE case
        default:
          break;
      }
    }
  } // End of while loop

  /* Cleanup */
  destroy_game(game);

  while (is_not_empty_queue(q)) {
    event_t event_data;
    if (get_queue(q, &event_data) == 0) {
      if (event_data.k)
        free(event_data.k);
      if (event_data.pack)
        free(event_data.pack);
    }
  }
  delete_queue(q);

  if (cleanup()) {
    printf("\x1b[0;31mProgram execution Failed\x1b[0m\n");
    return 1;
  }

  printf("\x1b[32mProgram executed with success!\x1b[0m");
  return 0;
}
