#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>
#include <controller/KBC/keyboard/keyboard.h>
#include <controller/KBC/mouse/mouse.h>
#include <controller/timer/timer.h>
#include <controller/video_gr/video_gr.h>
#include <model/player.h>
#include <model/wall.h>
#include <queue.h>
#include <controller/event.h>
#include "model/cursor.h"
#include "view/view.h"


extern int counter;

uint8_t secs=0,mins=0,hours=0;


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
  queue_t *q = new_queue(10, sizeof(event_t));

  unsigned h_res = get_hres();
  unsigned v_res = get_vres();

  printf("\x1b[32mResolution: %ux%u\x1b[0m\n", h_res, v_res);

  // Load level 1 walls
  wall_array_t wall_arr = load_walls_from_array(level1, LEVEL1_ROWS, 13, 13);

  // Draw static walls ONCE to the back buffer
  vg_fill(0);
  for (int i = 0; i < wall_arr.count; ++i) {
      wall_draw(wall_arr.walls[i]);
  }

  uint8_t *background_buffer = malloc(get_vram_size());
  if (!background_buffer) {
    printf("Failed to allocate background buffer\n");
    return 1;
  }
  memcpy(background_buffer, get_back_buffer(), get_vram_size());

  //Create and draw player att center
  player_t * player = player_init(h_res/2, v_res/2);
  if (player == NULL) {
    vg_exit();
    printf("\x1b[0;31mError creating player\x1b[0m\n");
    return 1;
  }
  extern int num_byte; // num_byte from mouse.c


  sprite_t* cursor_sprite = create_sprite(cursor_xpm, h_res / 4, v_res / 4); //TODO: CHANGE CURSOR
  if (cursor_sprite == NULL) {
    destroy_player(player);
    vg_exit(); 
    printf("\x1b[0;31mError creating cursor sprite\x1b[0m\n");
    return 1;
  }
  position_t *cursor_pos = get_sprite_pos(cursor_sprite);


  if (player_draw(player)) {
    vg_exit();
    printf("\x1b[0;31mError drawing player\x1b[0m\n");
    return 1;
  } 

  /* Interruptions */  
  int ipc_status;
  message msg;

  //timer
  uint8_t bit_no = 2;
  int irq_set_t = BIT(bit_no);
  if (timer_subscribe_int(&bit_no)!=0) {
    cleanup();
    printf("\x1b[0;31mError usubscribing timer\x1b[0m\n");
    return 1;
  }

  //Keyboard
  uint8_t bitno = 5;
  int irq_set_k = BIT(bitno);
  struct key k;
  k.size = 0; 
  k.bytes[0] = 0;
  k.bytes[1] = 0;
  uint8_t current_scancode_byte = 0;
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

  uint8_t kbd_scancode_bytes[2];
  int kbd_scancode_idx = 0;


  while(current_scancode_byte != ESC_KEY) {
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

            if(counter%60==0){
              secs++;
            }

            if(secs==60){
              mins++;
              secs=0;
            }

            if(mins==60){
              hours++;
              mins=0;
            }

            

            while(is_not_empty_queue(q)) {
              event_t dequeued_event; 
              if (get_queue(q, &dequeued_event) != 0) {
                 printf("Error getting event from queue or queue empty.\n");
                 break; 
              }
              
              handle_event(&dequeued_event, player);

              if (dequeued_event.k) {
                free(dequeued_event.k);
                dequeued_event.k = NULL;
              }
              if (dequeued_event.pack) {
                free(dequeued_event.pack);
                dequeued_event.pack = NULL;
              }
            }

            //vg_fill(0);
            memcpy(get_back_buffer(), background_buffer, get_vram_size());
            player_draw(player); 
            if (draw_timer(hours,mins, secs,h_res/4, v_res / 2)){
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              vg_exit(); 
              printf("no");
            };
            draw_sprite(cursor_sprite); // Draw the cursor
            // vg_draw_other_elements(); // Draw background, UI, enemies etc. here

            vg_copy_buffer(); // Update the screen
          }

          //KEYBOARD
          if (msg.m_notify.interrupts & irq_set_k) {
            kbd_int_handler(); // Read scancode byte
            uint8_t read_byte = get_scan_code();
            current_scancode_byte = read_byte; 

            if (read_byte == 0) continue; 

            if (kbd_scancode_idx == 0) { 
                kbd_scancode_bytes[0] = read_byte;
                if (read_byte == FIRST_BYTE_SCANCODE) {
                    kbd_scancode_idx = 1; 
                } else { 
                    k.bytes[0] = kbd_scancode_bytes[0];
                    k.bytes[1] = 0;
                    k.size = 1;
                    kbd_scancode_idx = 0; 

                    event_t *e = new_keyboard_event(&k);
                    if (e) {
                        if(put_queue(q, e) != 0) { if(e->k) free(e->k); free(e); } 
                        else { free(e); } 
                    }
                }
            } else { 
                kbd_scancode_bytes[1] = read_byte;
                k.bytes[0] = kbd_scancode_bytes[0];
                k.bytes[1] = kbd_scancode_bytes[1];
                k.size = 2;
                kbd_scancode_idx = 0; 

                event_t *e = new_keyboard_event(&k);
                if (e) {
                    if(put_queue(q, e) != 0) { if(e->k) free(e->k); free(e); }
                    else { free(e); }
                }
            }
          }

          //MOUSE
          if (msg.m_notify.interrupts & irq_set_m) {
            mouse_ih(); 
            if (num_byte == 3) { 
              struct packet current_mouse_pack = get_mouse_packet(); 

              cursor_pos->x += current_mouse_pack.delta_x;
              cursor_pos->y -= current_mouse_pack.delta_y; 

              unsigned int c_width = get_sprite_width(cursor_sprite);
              unsigned int c_height = get_sprite_height(cursor_sprite);

              if (cursor_pos->x < 0) cursor_pos->x = 0;
              if (cursor_pos->y < 0) cursor_pos->y = 0;
              if (cursor_pos->x + c_width > h_res) cursor_pos->x = h_res - c_width;
              if (cursor_pos->y + c_height > v_res) cursor_pos->y = v_res - c_height;

              event_t *e = new_mouse_event(&current_mouse_pack);
              if (e) {
                  if(put_queue(q, e) != 0) { if(e->pack) free(e->pack); free(e); }
                  else { free(e); } 
              }
              
              num_byte = 0; 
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
  destroy_sprite(cursor_sprite);

  for (int i = 0; i < wall_arr.count; ++i) destroy_wall(wall_arr.walls[i]);
  free(wall_arr.walls);

  while(is_not_empty_queue(q)) {
      event_t event_data;
      if (get_queue(q, &event_data) == 0) { 
          if (event_data.k) free(event_data.k);
          if (event_data.pack) free(event_data.pack);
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
