// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>
#include <mouse.h>
#include <i8254.h>

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

extern int counter; 
extern struct packet pack;
extern int num_byte;

int (mouse_test_packet)(uint32_t cnt) {
  uint32_t packets = 0;
  uint8_t bit_no_mouse = 3;
  int ipc_status;
  message msg;

  if (mouse_nable_data_reporting() != 0) {
    printf("Error failed to enable mouse data reporting.");
    mouse_unsubscribe_int();
    return 1;
  }

  int irq_set = BIT(bit_no_mouse);
  if (mouse_subscribe_int(&bit_no_mouse)) {
    printf("Error subscribing mouse.");
    return 1;
  }

  while(packets < cnt) {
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
            mouse_ih();
            if (num_byte == 3) {
              mouse_print_packet(&pack);
              packets++;
            }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }

  if (mouse_unsubscribe_int() != 0) {
    printf("Error unsubscribing mouse.\n");
    return 1;
  }

  if (mouse_disable_data_reporting() != 0) {
    printf("Error disabling mouse.\n");
    return 1;
  }

  return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
  int ipc_status;
  message msg;
  int r;
  uint8_t bit_no_mouse = MOUSE_IRQ; 
  uint8_t bit_no_timer = TIMER0_IRQ;

  int max_idle_ticks = idle_time * sys_hz(); // sys_hz() gives frequency
  counter = 0; // Reset timer counter
  num_byte = 0; // Reset mouse packet byte counter

  if (mouse_nable_data_reporting() != 0) {
    printf("Error: Failed to enable mouse data reporting.\n");
    mouse_unsubscribe_int(); // Clean up mouse subscription
    timer_unsubscribe_int(); // Clean up timer subscription
    return 1;
  }

  uint32_t irq_set_timer = BIT(bit_no_timer);
  if (timer_subscribe_int(&bit_no_timer) != 0) {
    printf("Error: Failed to subscribe Timer 0 interrupts.\n");
    return 1;
  }

  uint32_t irq_set_mouse = BIT(bit_no_mouse); // Mask for mouse
  if (mouse_subscribe_int(&bit_no_mouse) != 0) {
    printf("Error: Failed to subscribe Mouse interrupts.\n");
    timer_unsubscribe_int(); // Clean up timer subscription
    return 1;
  }

  printf("Waiting for interrupts. Timeout after %u seconds of inactivity.\n", idle_time);

  // 4. Interrupt Loop
  while(counter < max_idle_ticks) {
    // Get a request message.
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }

    if (is_ipc_notify(ipc_status)) { // Received notification
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: // Hardware interrupt notification
          // Check if it's Timer 0 interrupt
          if (msg.m_notify.interrupts & irq_set_timer) {
            timer_int_handler(); // Increment timer counter
          }
          // Check if it's Mouse interrupt
          if (msg.m_notify.interrupts & irq_set_mouse) {
            mouse_ih(); // Read and process byte

            // Check if a full packet was received
            if (num_byte == 3) {
              mouse_print_packet(&pack); // Print the packet
              num_byte = 0; // Reset for the next packet
              counter = 0; // *** Reset idle timer ***
            }
          }
          break;
        default:
          break;
      }
    }
  }
  printf("\nIdle time reached. Exiting.\n");

  if (mouse_unsubscribe_int() != 0) {
    printf("Error: Failed to unsubscribe Mouse interrupts.\n");
    // Fall through to unsubscribe timer, but report error
    timer_unsubscribe_int();
    mouse_disable_data_reporting();
    return 1;
  }

  if (timer_unsubscribe_int() != 0) {
    printf("Error: Failed to unsubscribe Timer 0 interrupts.\n");
    mouse_disable_data_reporting();
    return 1;
  }

  if (mouse_disable_data_reporting() != 0) {
    printf("Error: Failed to disable mouse data reporting during cleanup.\n");
    return 1;
  }

  return 0;
}


int (mouse_test_gesture)(uint8_t min_length, uint8_t tolerance) {
  typedef enum {INIT, UP, DOWN, COMPLETE} state_t;
  
  state_t state = INIT;
  int16_t total_x = 0, total_y = 0;
  uint8_t bit_no = MOUSE_IRQ;
  int ipc_status;
  message msg;

  if (mouse_nable_data_reporting() != 0) return 1;
  if (mouse_subscribe_int(&bit_no) != 0) return 1;

  uint32_t irq_set = BIT(bit_no);

  while (state != COMPLETE) {
      int r = driver_receive(ANY, &msg, &ipc_status);
      if (r != 0) {
          printf("driver_receive failed with: %d", r);
          continue;
      }

      if (is_ipc_notify(ipc_status)) { 
          switch (_ENDPOINT_P(msg.m_source)) {
              case HARDWARE: {
                  if (msg.m_notify.interrupts & irq_set) {
                      mouse_ih();

                      if (num_byte == 3) {
                        mouse_print_packet(&pack);
                          bool left_pressed = pack.lb;
                          bool right_pressed = pack.rb;
                          bool middle_pressed = pack.mb;

                          switch (state) {
                              case INIT:
                                  // only pressing left button 
                                  if (left_pressed && !right_pressed && !middle_pressed) {
                                      state = UP;
                                      total_x = 0;
                                      total_y = 0;
                                  }
                                  break;

                              case UP:
                                  // left button was released 
                                  if (!left_pressed && !right_pressed && !middle_pressed) {
                                      if (total_x >= min_length && total_y > total_x) {
                                          state = DOWN;
                                          total_x = 0;
                                          total_y = 0;
                                      } else {
                                          state = INIT;
                                      }
                                  }
                                else if (right_pressed || middle_pressed ||
                                           pack.delta_x < -tolerance || 
                                           pack.delta_y > tolerance) {
                                      state = INIT;
                                  }
                                  else {
                                      total_x += abs(pack.delta_x);
                                      total_y += abs(pack.delta_y);
                                  }
                                  break;

                              case DOWN:
                                  if (!right_pressed && !left_pressed && !middle_pressed) {
                                      if (total_x >= min_length && total_y > total_x) {
                                          state = COMPLETE;
                                      } else {
                                          state = INIT;
                                      }
                                  }
                                  else if (left_pressed || middle_pressed ||
                                           pack.delta_x < -tolerance || 
                                           pack.delta_y < -tolerance) {
                                      state = INIT;
                                  }
                                  else {
                                      total_x += abs(pack.delta_x);
                                      total_y += abs(pack.delta_y);
                                  }
                                  break;

                              default:
                                  break;
                          }
                      }
                  }
                  break;
              }
          }
      }
  }

  mouse_unsubscribe_int();
  mouse_disable_data_reporting();
  return 0;
}

int (mouse_test_remote)(uint16_t period, uint8_t cnt) {
    /* This year you need not implement this. */
    printf("%s(%u, %u): under construction\n", __func__, period, cnt);
    return 1;
}
