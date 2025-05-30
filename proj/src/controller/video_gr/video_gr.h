#ifndef __VIDEO_GR_H
#define __VIDEO_GR_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <lcom/xpm.h>
/** @defgroup video video
 * @{
 *
 * Functions for using the video graphics
 */

typedef enum color_mode {
  DIRECT,
  INDEXED,
  OTHER
} color_mode;

void* (vg_init)(uint16_t mode);

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

int(vg_draw_rectangle)(uint16_t x, uint16_t y,uint16_t width, uint16_t height, uint32_t color);
int (vg_draw_rectangles)(uint8_t no_rectangles, uint32_t first, uint8_t step);
int (vg_fill)(uint32_t color);

void (vg_copy_buffer)();
int (draw_xpm)(xpm_image_t img, uint16_t x, uint16_t y, bool flip);

unsigned int get_hres();
unsigned int get_vres();
unsigned int get_bytes_per_pixel();

uint8_t* get_back_buffer();
size_t get_vram_size();

#endif /* __VIDEO_GR_H */
