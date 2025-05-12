#ifndef __MOUSE_H
#define __MOUSE_H

#include <stdbool.h>
#include <stdint.h>
#include "../i8042.h"

/** @defgroup mouse mouse
 * @{
 *
 * Functions for using the i8042 mouses
 */

/**
 * @brief Subscribes and enables Mouse interrupts
 *
 * @param bit_no address of memory to be initialized with the
 *         bit number to be set in the mask returned upon an interrupt
 * @return Return 0 upon success and non-zero otherwise
 */
int (mouse_subscribe_int)(uint8_t *bit_no_mouse);


/**
 * @brief Unsubscribes Mouse interrupts
 *
 * @return Return 0 upon success and non-zero otherwise
 */
int(mouse_unsubscribe_int)();

int(mouse_nable_data_reporting)();
int(mouse_disable_data_reporting)();
int(mouse_write_cmd)(uint8_t cmd);
void(mouse_ih)();
void(handle_buttons)(struct packet pack);

struct packet get_mouse_packet();


#endif /* __MOUSE_H  */
