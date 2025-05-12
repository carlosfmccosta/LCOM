#include "event.h"

struct event {
  event_type type;     /**< Keyboard key */
  struct packet pack;  /**< Mouse key */
  struct key k;             /**< Keyboard key */
};

int handle_event(event_t * e) {
  //Write logi to handle event
  return 0;
}

event_t *create_empty_event() {
  event_t *event = (event_t *)malloc(sizeof(event_t));
  if (event == NULL) {
    return NULL;
  }

  return event;
}


event_t *new_keyboard_event(struct key k) {
  event_t *event = (event_t *)malloc(sizeof(event_t));
  if (!event) {
    return NULL;
  }

  // Set event type
  event->type = EVENT_KEYBOARD;

  // Copy key
  event->k = k;

  return event;
}

event_t * new_mouse_event(struct packet pack) {
  event_t *event = (event_t *)malloc(sizeof(event_t));
  if (!event) {
    return NULL;
  }

  // Set event type
  event->type = EVENT_MOUSE;

  // Copy packet
  event->pack = pack;

  return event;
}
