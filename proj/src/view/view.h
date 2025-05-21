#ifndef _VIEW_H_
#define _VIEW_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>
#include <controller/KBC/keyboard/keyboard.h>
#include <controller/KBC/mouse/mouse.h>
#include <controller/timer/timer.h>
#include "model/numbers.h"
#include <controller/video_gr/video_gr.h>

int draw_timer(uint8_t hours, uint8_t minutes, uint8_t seconds, uint16_t x, uint16_t y);

#endif
