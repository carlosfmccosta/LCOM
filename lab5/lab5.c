// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>
#include <video_gr.h>

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab5/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
  vg_init(mode);
  sleep(delay);
  vg_exit();
  return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {
  vg_init(mode);

  if (vg_draw_rectangle(x, y, width, height, color)) {
    printf("Error drawing rectangle.");
    return 1;
  }
  loop_keyboard();

  vg_exit();
  return 0;
}

int(video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  vg_init(mode);

  if (vg_draw_rectangles(no_rectangles, first, step)) {
    printf("Error drawing rectangle.");
    return 1;
  }
  loop_keyboard();

  vg_exit();
  return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  vg_init(0x105);
  xpm_image_t img;

  xpm_load(xpm, XPM_INDEXED, &img);
  if (draw_xpm(img, x, y)) {
    return 1;
  }

  loop_keyboard();

  vg_exit();
  return 0;
}

extern uint8_t scan_code;
extern int counter;

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf, int16_t speed, uint8_t fr_rate) {
  vg_init(0x105);
  xpm_image_t img;

  xpm_load(xpm, XPM_INDEXED, &img);
  int x = xi;
  int y = yi;

  int prevX = x;
  int prevY = y;

  int ipc_status;
  message msg;

  int size = 1;
  bool first = true;

  //timer
  u_int8_t bit_no = 2;
  int irq_set = BIT(bit_no);
  if (timer_subscribe_int(&bit_no)!=0) {
    return 1;
  }

  //Keyboard
  u_int8_t bitno = 5;
  int irq_set_k = BIT(bitno);
  uint8_t bytes[2];
  if (kbd_subscribe_int(&bitno)!=0) {
    return 1;
  }

  while(scan_code != ESC_KEY) {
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
            if (counter == 60/fr_rate && speed > 0) {
              vg_draw_rectangle(prevX, prevY, img.width, img.height, 0);
              if (draw_xpm(img, x, y)) {
                return 1;
              }

              prevX = x;
              prevY = y;

              if (xi != xf) {
                if (x+speed > xf) {
                  x = xf;
                } else {
                  x += speed;
                }
              } else {
                if (y+speed > yf) {
                  y = yf;
                } else {
                  y += speed;
                }
              }
              counter = 0;
            } else if (speed < 0 && counter == 60/fr_rate * abs(speed)) {
              vg_draw_rectangle(prevX, prevY, img.width, img.height, 0);
              if (draw_xpm(img, x, y)) {
                return 1;
              }

              prevX = x;
              prevY = y;

              if (xi != xf) {
                if (x+1 >= xf) {
                  x = xf;
                } else {
                  x++;
                }
              } else {
                if (y+1 >= yf) {
                  y = yf;
                } else {
                  y++;
                }
              }
              counter = 0;
            }
            timer_int_handler();
          }
          if (msg.m_notify.interrupts & irq_set_k) {
            kbd_int_handler(); //call interrupt handler
            if (first) {
              bytes[0] = scan_code; //store first byte
              //check if it is a 2 byte scan code
              size = kbd_code_size(scan_code);
              first = false;
            }
            if (size == 2 && !first) {
              bytes[1] = scan_code;
            } else {
              first = true;
            }

            if (scan_code == ESC_KEY) {
              break;
            }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }

  if (kbd_unsubscribe_int() != 0 || timer_unsubscribe_int() != 0) {
    return 1;
  }

  vg_exit();
  return 0;
}

int(video_test_controller)() {
  /* To be completed */
  printf("%s(): under construction\n", __func__);

  return 1;
}
