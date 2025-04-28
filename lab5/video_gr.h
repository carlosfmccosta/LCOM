#ifndef __VIDEO_GR_H
#define __VIDEO_GR_H

#include <stdbool.h>
#include <stdint.h>

/** @defgroup video video
 * @{
 *
 * Functions for using the video graphics
 */

void* (vg_init)(uint16_t mode);

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);
int (loop_keyboard)();


#endif /* __VIDEO_GR_H */
