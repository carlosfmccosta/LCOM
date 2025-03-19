#include <lcom/lcf.h>
#include <keyboard.h>

int hook_id;
uint8_t scan_code;
bool make;

int (kbd_subscribe_int)(uint8_t *bit_no) {
  hook_id = *bit_no;
  if (sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE|IRQ_EXCLUSIVE, &hook_id) == 0) {
    return 0;
  }
  printf("Error: Subscribing keyboard failed.\n");
  return 1;
}

int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&hook_id) == 0) {
    return 0;
  }
  printf("Error: UnSubscribing keyboard failed.\n");
  return 1;
}

void (kbd_int_handler)() {
  scan_code = kbd_read_scancode();
}

int (kbd_read_scancode)() {
  uint8_t stat;
  //Read value from KBD OUT buffer
  while( 1 ) {
    util_sys_inb(KBD_CMD_WRT_ADDR, &stat); /* assuming it returns OK */
    /* loop while 8042 output buffer is empty */
    if( stat & OBF ) {
      util_sys_inb(KBC_OUT_BUF, &scan_code); /* ass. it returns OK */
      if ( (stat &(PARITY | TIMEOUT)) == 0 ) {
        make = ((scan_code & BIT(7)) == BIT(7));

        return scan_code;
      } else {
        printf("Error: Reading scancode failed.\n");
        return -1;
      }
    }
    tickdelay(micros_to_ticks(DELAY_US));
  }
}

int (kbd_code_size)(uint8_t code) {
  int size = 1;
  if (code == FIRST_BYTE_SCANCODE) {
    size = 2;
  }
  return size;
}

bool (kbd_code_size)(uint8_t code) {
  int size = 1;
  if (code == FIRST_BYTE_SCANCODE) {
    size = 2;
  }
  return size;
}
