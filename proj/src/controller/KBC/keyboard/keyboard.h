#ifndef __KEYBOARD_H
#define __KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>
#include "../i8042.h"

/** @defgroup keyboard keyboard
 * @{
 *
 * Functions for using the i8042 keyboards
 */

  struct key {
    uint8_t bytes[2];
    int size;
  };

/**
 * @brief Subscribes and enables Keyboard interrupts
 *
 * @param bit_no address of memory to be initialized with the
 *         bit number to be set in the mask returned upon an interrupt
 * @return Return 0 upon success and non-zero otherwise
 */
int (kbd_subscribe_int)(uint8_t *bit_no);


/**
 * @brief Unsubscribes Keyboard interrupts
 *
 * @return Return 0 upon success and non-zero otherwise
 */
int(kbd_unsubscribe_int)();

void (kbd_int_handler)();
int (kbd_read_scancode)(uint8_t *scan_code);
int (kbd_code_size)(uint8_t code);
bool (kbd_code_make)(uint8_t code);
uint8_t (read_byte)(uint8_t *data);
int (write_byte)(uint8_t cmd, uint8_t dest);

uint8_t (get_scan_code)();


#endif /* __KEYBOARD_H */

