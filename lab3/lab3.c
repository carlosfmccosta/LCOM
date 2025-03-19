#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include <keyboard.h>

#include <stdbool.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

extern uint8_t scan_code;

int(kbd_test_scan)() {
  int ipc_status;
  message msg;

  u_int8_t bit_no = 5;
  int irq_set = BIT(bit_no);

  uint8_t bytes[2];

  if (kbd_subscribe_int(&bit_no)!=0) {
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
            kbd_int_handler(); //call interrupt handler
            bytes[0] = scan_code; //store first byte
            //check if it is a 2 byte scan code
            int size = kbd_code_size(scan_code);
            if (size == 2) {
              kbd_int_handler(); //get second byte of code
              bytes[1] = scan_code;
            }

            //check if it is a make or a break code
            bool make = !((scan_code & BIT(7))>>7);

            //print
            kbd_print_scancode(make, size, bytes);
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
  }
  if (kbd_unsubscribe_int() != 0) {
    return 1;
  } 

  return 0;
}

int(kbd_test_poll)() {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
