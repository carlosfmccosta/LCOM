#ifndef STATE_H
#define STATE_H

#include <lcom/lcf.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

// Enum for states
typedef enum {
  INIT,
  DRAWING_FIRST_LINE,
  START_SECOND_LINE,
  DRAWING_SECOND_LINE
} state_t;

// Function prototypes
void (init_state_machine)(int x, int tol);  // Initialize the state machine
void (process_event)(struct mouse_ev ev);  // Process the event

//Global variables
state_t current_state; 
int x_len;
int tolerance;
float line_slope;
int16_t x_displacement;
int16_t y_displacement;

//Other Functions
float (compute_slope)(int16_t delta_x, int16_t delta_y);

#endif // STATE_H
