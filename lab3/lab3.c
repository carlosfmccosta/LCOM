#include <lcom/lcf.h>

#include <lcom/lab3.h>
#include <keyboard.h>
#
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

extern int counter;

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
  uint8_t status;
  uint8_t data = 0;
  uint8_t bytes[2];
  uint8_t cmd = read_command_byte();

  while(data != ESC_KEY) {
    //read status register
    if (util_sys_inb(KBD_CMD_REG, &status)) {
      printf("Error reading status");
      return -1;
    }
    if (((status & KBD_ST_OUTB) == 1) && ((status & KBD_ST_AUXB) == 0)) {
      if (util_sys_inb(KBC_OUT_BUF, &data)) {
        printf("Error reading output buffer");
        return -1;
      }
      bytes[0] = data; //store first byte
      //check if it is a 2 byte scan code
      int size = kbd_code_size(data);
      if (size == 2) {
        if (util_sys_inb(KBC_OUT_BUF, &data)) {
          printf("Error reading output buffer");
          return -1;
        }
        bytes[1] = data;
      }

      //check if it is a make or a break code
      bool make = kbd_code_make(data);
      //print
      kbd_print_scancode(make, size, bytes);
    }
  }
  //Set interrupts on
  write_command_byte(cmd);
  return 0;
}



int(kbd_test_timed_scan)(uint8_t n) {
  int ipc_status;
  message msg;
  u_int8_t no=2;
  int irq_set_timer=BIT(no);
  if(timer_subscribe_int(&no)!=0) return 1;

  u_int8_t bit_no = 5;
  int irq_set_kbd = BIT(bit_no);
  uint8_t bytes[2];
  if (kbd_subscribe_int(&bit_no)!=0) {
    return 1;
  }

  while((scan_code != ESC_KEY) && (counter< n*60)){
    int r = driver_receive(ANY, &msg, &ipc_status);
    if ( r != 0 ) { 
      printf("driver_receive failed with: %d", r);
          continue;
        }
        if(is_ipc_notify(ipc_status)){
          switch(_ENDPOINT_P(msg.m_source)){
            case HARDWARE:
            if(msg.m_notify.interrupts & irq_set_timer){
              timer_int_handler();
              if(counter%60==0){
                timer_print_elapsed_time();
              }
            }
            if (msg.m_notify.interrupts & irq_set_kbd) { /* subscribed interrupt */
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
              counter=0;
            }
            break;
            default:
             break;
          }
        }
  }
  if (kbd_unsubscribe_int() != 0 || timer_unsubscribe_int()!=0) {
    return 1;
  } 

  return 0;
}
