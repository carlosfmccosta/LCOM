#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>

//Drivers
#include <controller/KBC/keyboard/keyboard.h>
#include <controller/KBC/mouse/mouse.h>
#include <controller/timer/timer.h>
#include <controller/video_gr/video_gr.h>

//Others
#include <controller/event.h>
#include <model/player.h>
#include <model/wall.h>
#include "view/draw_timer.h"
#include <model/bullet.h>
#include <model/enemy.h>
#include <queue.h>
#include "view/health_bar.h"

//Assets
#include "assets/cursor.h"
#include "assets/ammo.h" 


#define MAX_BULLETS 50 

//Global vars
extern int counter;
extern int enemies;
uint8_t secs = 0, mins = 0,hours = 0;
bullet_t* bullets[MAX_BULLETS];
bool mouse_left_button_previously_pressed = false;
bool mouse_right_button_previously_pressed = false; 

// --- Reloading and Ammo Globals ---
#define MAX_AMMO_IN_MAGAZINE 3
#define RELOAD_DURATION_SECONDS 1 // Reload takes 1 second
int current_ammo_in_magazine = MAX_AMMO_IN_MAGAZINE;
bool is_reloading = false;
int reload_timer_ticks = 0; 

sprite_t* ammo_display_sprite = NULL; 


// Forward declaration for collision check if it's in this file
static bool check_collision(sprite_t* sp1, sprite_t* sp2);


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
  
  if (ammo_display_sprite) { 
      destroy_sprite(ammo_display_sprite);
      ammo_display_sprite = NULL;
  }

  return status;
}

static bool check_collision(sprite_t* sp1, sprite_t* sp2) {
    if (!sp1 || !sp2) return false;

    position_t* pos1 = get_sprite_pos(sp1);
    uint16_t w1 = get_sprite_width(sp1);
    uint16_t h1 = get_sprite_height(sp1);

    position_t* pos2 = get_sprite_pos(sp2);
    uint16_t w2 = get_sprite_width(sp2);
    uint16_t h2 = get_sprite_height(sp2);

    // Check if one rectangle is on the left side of the other
    if (pos1->x + w1 < pos2->x || pos2->x + w2 < pos1->x) {
        return false;
    }
    // Check if one rectangle is above the other
    if (pos1->y + h1 < pos2->y || pos2->y + h2 < pos1->y) {
        return false;
    }
    // If none of the above, they are colliding
    return true;
}

int (proj_main_loop)(int argc, char *argv[]) {
  //Set Graphics Mode
  vg_init(0x105);

  //Create an event queue
  queue_t *q = new_queue(10, sizeof(event_t));

  //Dimensions of screen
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

  extern int num_byte; // num_byte from mouse.c

  /***********************/
  /******* Bullets *******/
  /***********************/
  for (int i = 0; i < MAX_BULLETS; ++i) {
    bullets[i] = NULL;
  }

  /***********************/
  /******* PLAYER ********/
  /***********************/
  player_t * player = player_init(h_res/2, v_res/2);
  if (player == NULL) {
    vg_exit();
    printf("\x1b[0;31mError creating player\x1b[0m\n");
    return 1;
  }

  /***********************/
  /******* ENEMIES *******/
  /***********************/
  enemy_t* enemy[MAX_ENEMIES];
  
  for(int i=0; i<MAX_ENEMIES; ++i) enemy[i] = NULL; 

 if (create_enemies(enemy, h_res/3, v_res/4, INITIAL_ENEMIES)){
    destroy_player(player);
    vg_exit();
    printf("\x1b[0;31mError creating enemy\x1b[0m\n");
    return 1;
 }

  /***********************/
  /***** HEALTH BAR ******/
  /***********************/
  xpm_map_t h_bar_arr[1] = {heart_xpm};
  sprite_t* h_bar = create_sprite(h_bar_arr, 1, 10, 20); 
  if (h_bar == NULL) {
    destroy_player(player);
    destroy_enemies(enemy);
    vg_exit(); 
    printf("\x1b[0;31mError creating health bar sprite\x1b[0m\n");
    return 1;
  }

  /***********************/
  /******* CURSOR ********/
  /***********************/
  xpm_map_t cursor_arr[1] = {cursor_xpm};
  sprite_t* cursor_sprite = create_sprite(cursor_arr, 1, h_res / 4, v_res / 4);
  if (cursor_sprite == NULL) {
    destroy_player(player);
    destroy_enemies(enemy);
    destroy_sprite(h_bar);
    vg_exit(); 
    printf("\x1b[0;31mError creating cursor sprite\x1b[0m\n");
    return 1;
  }
  position_t *cursor_pos = get_sprite_pos(cursor_sprite);

  /***********************/
  /******** TIMER ********/
  /***********************/
  draw_timer_t * ts = create_timer(5, 5);
  if (ts == NULL) {
    destroy_player(player);
    destroy_enemies(enemy);
    destroy_sprite(h_bar);
    destroy_sprite(cursor_sprite);
    vg_exit();
    printf("\x1b[0;31mError creating timer\x1b[0m\n");
    return 1;
  }

  // --- Create Ammo Display Sprite ---
  xpm_map_t ammo_xpm_map[1] = {ammo_xpm}; 
  ammo_display_sprite = create_sprite(ammo_xpm_map, 1, 0, 0); 
  if (!ammo_display_sprite) {
    destroy_player(player);
    destroy_enemies(enemy);
    destroy_sprite(h_bar);
    destroy_sprite(cursor_sprite);
    destroy_timer(ts);
    vg_exit();
    printf("Error creating ammo display sprite\n");
    return 1;
  }

  /* Interruptions */  
  int ipc_status;
  message msg;
  uint8_t bit_no_timer = 2;
  int irq_set_t = BIT(bit_no_timer);
  if (timer_subscribe_int(&bit_no_timer)!=0) {
    printf("\x1b[0;31mError subscribing timer\x1b[0m\n"); // Corrected typo
    return 1;
  }

  //Keyboard
  uint8_t bit_no_kbd = 5; 
  int irq_set_k = BIT(bit_no_kbd);
  struct key k;
  k.size = 0; 
  k.bytes[0] = 0;
  k.bytes[1] = 0;
  uint8_t current_scancode_byte = 0;
  if (kbd_subscribe_int(&bit_no_kbd)!=0) {
    // cleanup();
    printf("\x1b[0;31mError subscribing keyboard\x1b[0m\n");
    return 1;
  }

  //Mouse
  uint8_t bit_no_mouse = 3;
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

  // Initialize ammo and reload state
  current_ammo_in_magazine = MAX_AMMO_IN_MAGAZINE;
  is_reloading = false;
  reload_timer_ticks = 0;
  mouse_left_button_previously_pressed = false; 
  mouse_right_button_previously_pressed = false;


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

            // --- RELOAD TIMER LOGIC ---
            if (is_reloading) {
                reload_timer_ticks++;
                if (reload_timer_ticks >= RELOAD_DURATION_SECONDS * 60) {
                    current_ammo_in_magazine = MAX_AMMO_IN_MAGAZINE;
                    is_reloading = false;
                    reload_timer_ticks = 0;
                }
            }
            // --- END RELOAD TIMER LOGIC ---

            // --- ENEMY UPDATE LOGIC ---
            if(counter%60==0){
              move_enemies(enemy,h_res, v_res, &wall_arr);
              secs++;
            }

            if(secs==60){
              if(enemies<MAX_ENEMIES){if (create_enemies(enemy, h_res/4, v_res/2, ADD_ENEMIES)){
                  destroy_player(player);
                  destroy_sprite(cursor_sprite);
                  destroy_enemies(enemy);
                  destroy_timer(ts);
                  cleanup();
                  printf("\x1b[0;31mError creating another enemy\x1b[0m\n");
                  return 1;
                }}
              
              mins++;
              secs = 0;
            }
            if (mins >= 60) {
              hours++;
              mins = 0;
            }

            // --- EVENT HANDLING LOGIC ---
            while(is_not_empty_queue(q)) {
              event_t dequeued_event; 
              if (get_queue(q, &dequeued_event) == 0) { // Check return value of get_queue
                 handle_event(&dequeued_event, player, wall_arr); 
                 if (dequeued_event.k) { free(dequeued_event.k); }
                 if (dequeued_event.pack) { free(dequeued_event.pack); }
              } else {
                 break; 
              }
            }
            // --- END EVENT HANDLING LOGIC ---


            // --- BULLET UPDATE LOGIC ---
            for (int i = 0; i < MAX_BULLETS; ++i) {
                if (bullets[i] != NULL) { // Check for NULL before accessing active
                    if (bullets[i]->active) {
                        bullet_move(bullets[i]);
                        bullet_check_bounds_deactivate(bullets[i], h_res, v_res);
                    }
                }
            }
            // --- END BULLET UPDATE LOGIC ---

            // --- COLLISION DETECTION LOGIC ---
            for (int i = 0; i < MAX_BULLETS; ++i) {
                if (bullets[i] != NULL && bullets[i]->active) {
                    for (int j = 0; j < enemies; ++j) { // 'enemies' is the global count from enemy.c
                        if (enemy[j] != NULL && enemy[j]->active) { // Check enemy[j] is not NULL
                            if (check_collision(bullets[i]->sprite, enemy[j]->sprite)) {
                                bullets[i]->active = false; 
                                enemy[j]->active = false;   
                            }
                            if (collides_with_any_wall(bullets[i]->sprite, &wall_arr)) {
                                bullets[i]->active = false; 
                            }
                        }
                    }
                }
            }
            // --- END COLLISION DETECTION LOGIC ---

            // --- POST-COLLISION BULLET CLEANUP ---
            for (int i = 0; i < MAX_BULLETS; ++i) {
                if (bullets[i] != NULL && !bullets[i]->active) {
                    destroy_bullet(bullets[i]);
                    bullets[i] = NULL;
                }
            }
            // --- END POST-COLLISION BULLET CLEANUP ---


            // --- DRAWING PHASE ---
            vg_fill(0); 

            // Walls
            memcpy(get_back_buffer(), background_buffer, get_vram_size());

            if (draw_health_bar(get_player_health(player), h_bar)) {
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              destroy_sprite(h_bar);
              destroy_timer(ts);
              destroy_enemies(enemy);
              cleanup();
              printf("\x1b[0;31mError drawing health bar\x1b[0m\n");
            }

            if (ammo_display_sprite) { 
                position_t* ammo_sprite_pos = get_sprite_pos(ammo_display_sprite);
                
                sprite_t* health_sprite_ref = h_bar; 
                position_t* health_bar_initial_pos = get_sprite_pos(health_sprite_ref); 
                uint16_t health_sprite_h = get_sprite_height(health_sprite_ref);

                uint16_t ammo_w = get_sprite_width(ammo_display_sprite);
                uint16_t ammo_spacing = 2; 
                
                ammo_sprite_pos->y = health_bar_initial_pos->y + health_sprite_h + 5; 

                for (int i = 0; i < current_ammo_in_magazine; ++i) {
                    // Use the health_bar_initial_pos->x which is consistently 10
                    ammo_sprite_pos->x = health_bar_initial_pos->x + (i * (ammo_w + ammo_spacing));
                    if (draw_sprite(ammo_display_sprite)) { return 1; }
                }
            }

            if (player_draw(player)) { 
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              destroy_sprite(h_bar);
              destroy_timer(ts);
              destroy_enemies(enemy);
              cleanup();
              printf("\x1b[0;31mError drawing player\x1b[0m\n");
              return 1;
            }

            if (draw_enemies(enemy)) {
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              destroy_sprite(h_bar);
              destroy_timer(ts);
              destroy_enemies(enemy);
              cleanup();
              printf("\x1b[0;31mError drawing enemies\x1b[0m\n");
              return 1;
            }
             
            // Draw bullets
            for (int i = 0; i < MAX_BULLETS; ++i) {
                if (bullets[i] != NULL && bullets[i]->active) {
                    bullet_draw(bullets[i]);
                }
            }

            if (draw_timer(ts, hours, mins, secs, 10, 10)) {
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              destroy_sprite(h_bar);
              destroy_enemies(enemy);
              destroy_timer(ts);
              cleanup();
              printf("\x1b[0;31mError drawing timer\x1b[0m\n");
            };

            if (draw_sprite(cursor_sprite)) {
              destroy_player(player);
              destroy_sprite(cursor_sprite);
              destroy_sprite(h_bar);
              destroy_timer(ts);
              destroy_enemies(enemy);
              cleanup();
              printf("\x1b[0;31mError drawing cursor\x1b[0m\n");
            }

            vg_copy_buffer(); 
          } // End of Timer interrupt

          //KEYBOARD INTERRUPT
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
                    else { if(e->k) free(e->k); free(e); }
                }
            }
          } 

          //MOUSE INTERRUPT
          if (msg.m_notify.interrupts & irq_set_m) {
            mouse_ih(); 
            if (num_byte == 3) { 
              struct packet current_mouse_pack = get_mouse_packet(); 
              num_byte = 0; // Reset for next packet

              // Update cursor position
              cursor_pos->x += current_mouse_pack.delta_x;
              cursor_pos->y -= current_mouse_pack.delta_y; 

              // Cursor boundary checks
              uint16_t c_width = get_sprite_width(cursor_sprite);
              uint16_t c_height = get_sprite_height(cursor_sprite);
              if (cursor_pos->x < 0) cursor_pos->x = 0;
              if (cursor_pos->y < 0) cursor_pos->y = 0;
              if ((unsigned)cursor_pos->x + c_width > h_res) cursor_pos->x = h_res - c_width;
              if ((unsigned)cursor_pos->y + c_height > v_res) cursor_pos->y = v_res - c_height;

              bool lb_current = current_mouse_pack.lb;
              bool rb_current = current_mouse_pack.rb;

              // --- BULLET FIRING LOGIC (LEFT CLICK) ---
              if (lb_current && !mouse_left_button_previously_pressed) {
                  if (current_ammo_in_magazine > 0 && !is_reloading) {
                      for (int i = 0; i < MAX_BULLETS; ++i) {
                          if (bullets[i] == NULL) { // Find an empty slot for a new bullet
                              position_t *player_pos = get_player_pos(player);
                              uint16_t player_width = get_player_width(player);
                              uint16_t player_height = get_player_height(player);
                              
                              int16_t bullet_start_x = player_pos->x + player_width / 2;
                              int16_t bullet_start_y = player_pos->y + player_height / 2;
                              
                              int16_t bullet_target_x = cursor_pos->x + c_width / 2;
                              int16_t bullet_target_y = cursor_pos->y + c_height / 2;

                              bullets[i] = bullet_init(bullet_start_x, bullet_start_y, bullet_target_x, bullet_target_y);
                              current_ammo_in_magazine--;
                              break; 
                          }
                      }
                  } else if (current_ammo_in_magazine == 0 && !is_reloading) {
                  }
              }
              mouse_left_button_previously_pressed = lb_current;
              // --- END BULLET FIRING LOGIC ---

              // --- RELOAD LOGIC (RIGHT CLICK) ---
              if (rb_current && !mouse_right_button_previously_pressed) {
                  if (!is_reloading && current_ammo_in_magazine < MAX_AMMO_IN_MAGAZINE) {
                      is_reloading = true;
                      reload_timer_ticks = 0; 
                  }
              }
              mouse_right_button_previously_pressed = rb_current;
              // --- END RELOAD LOGIC ---
              
              // Queue mouse event (if needed for other things)
              event_t *e = new_mouse_event(&current_mouse_pack);
              if (e) {
                  if(put_queue(q, e) != 0) { if(e->pack) free(e->pack); free(e); }
                  else { if(e->pack) free(e->pack); free(e); } 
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
  destroy_player(player);
  destroy_sprite(cursor_sprite);
  destroy_sprite(h_bar);
  destroy_timer(ts);
  destroy_enemies(enemy); 
  if (ammo_display_sprite) { 
      destroy_sprite(ammo_display_sprite);
      ammo_display_sprite = NULL;
  }


  // Destroy any active bullets
  for (int i = 0; i < MAX_BULLETS; ++i) {
      if (bullets[i] != NULL) {
          destroy_bullet(bullets[i]);
          bullets[i] = NULL;
      }
  }

  // Cleanup event queue (free any remaining events and the queue itself)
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
