#include "event.h"

struct event {
  event_type type;     /**< Keyboard key */
  struct packet pack;  /**< Mouse key */
  uint8_t bytes[2];    /**< Keyboard key */
};

int handle(event_t * e) {
  
  return 0;
}