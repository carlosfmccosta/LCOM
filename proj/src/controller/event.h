#ifndef __EVENT_H
#define __EVENT_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "KBC/mouse/mouse.h"

typedef enum {
    EVENT_KEYBOARD,
    EVENT_MOUSE
} event_type;

struct event;
typedef struct event event_t;

int handle(event_t * e);

#endif //__EVENT_H
