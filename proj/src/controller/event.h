#ifndef __EVENT_H
#define __EVENT_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "KBC/mouse/mouse.h"
#include "KBC/keyboard/keyboard.h"

typedef enum {
    EVENT_KEYBOARD,
    EVENT_MOUSE
} event_type;

struct event;
typedef struct event event_t;

event_t * new_mouse_event(struct packet pack);
event_t *new_keyboard_event(struct key k);
event_t *create_empty_event();

int handle_event(event_t * e);

#endif //__EVENT_H
