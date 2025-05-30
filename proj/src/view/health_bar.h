#ifndef __HEALTH_BAR_H
#define __HEALTH_BAR_H

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdio.h>
#include "model/sprite.h"
#include "assets/heart.h"

int draw_health_bar(unsigned int health, sprite_t* h_bar);

#endif //__HEALTH_BAR_H
