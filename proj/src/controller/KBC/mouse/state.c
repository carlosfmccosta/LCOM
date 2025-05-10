#include "state.h"

bool var_exit = false;

void (init_state_machine)(int x, int tol) {
    current_state = INIT;
    x_len = x;
    tolerance = tol;
    line_slope = 0;
    x_displacement = 0;
    y_displacement = 0;
}

void (process_event)(struct mouse_ev ev) {
  switch (current_state) {
    case INIT:
      if (ev.type == LB_PRESSED) {
        current_state = DRAWING_FIRST_LINE;
        if (abs(ev.delta_x) > tolerance || abs(ev.delta_y) > tolerance) {
          init_state_machine(x_len, tolerance);
        } else {
          x_displacement += ev.delta_x;
          y_displacement += ev.delta_y;
        }
      }
      break;
    case DRAWING_FIRST_LINE:
      if (ev.type == LB_PRESSED) {
        if (abs(ev.delta_x) > tolerance || abs(ev.delta_y) > tolerance) {
          init_state_machine(x_len, tolerance);
        } else {
          x_displacement += ev.delta_x;
          y_displacement += ev.delta_y;
        }
      } else if (ev.type == LB_RELEASED) {
        line_slope = compute_slope(x_displacement, y_displacement);
        if (line_slope > 1 && x_displacement >= x_len) {
          current_state = START_SECOND_LINE;
          line_slope = 0;
          x_displacement = 0;
          y_displacement = 0;
        } else {
          init_state_machine(x_len, tolerance);
        }
      } else {
        init_state_machine(x_len, tolerance);
      }
      break;
    case START_SECOND_LINE:
      if (ev.type == RB_PRESSED) {
        current_state = DRAWING_SECOND_LINE;
        if (abs(ev.delta_x) > tolerance || abs(ev.delta_y) > tolerance) {
          init_state_machine(x_len, tolerance);
        } else {
          x_displacement += ev.delta_x;
          y_displacement += ev.delta_y;
        }
      } else if (ev.type == MOUSE_MOV || ev.type == LB_RELEASED || ev.type == RB_RELEASED) {
        if (abs(ev.delta_x) > tolerance || abs(ev.delta_y) > tolerance) {
          init_state_machine(x_len, tolerance);
        }
      } else {
        init_state_machine(x_len, tolerance);
      }
      break;
    case DRAWING_SECOND_LINE:
      if (ev.type == RB_PRESSED) {
        if (abs(ev.delta_x) > tolerance || abs(ev.delta_y) > tolerance) {
          init_state_machine(x_len, tolerance);
        } else {
          x_displacement += ev.delta_x;
          y_displacement += ev.delta_y;
        }
      } else if (ev.type == RB_RELEASED) {
        line_slope = compute_slope(x_displacement, y_displacement);
        if (line_slope < -1 && x_displacement >= x_len) {
          var_exit = true;
          line_slope = 0;
          x_displacement = 0;
          y_displacement = 0;
        } else {
          init_state_machine(x_len, tolerance);
        }
      } else {
        init_state_machine(x_len, tolerance);
      }
      break;
    default:
      init_state_machine(x_len, tolerance);
      break;
  }
}

// Helper function to compute the slope of a line
float (compute_slope)(int16_t delta_x, int16_t delta_y) {
    if (delta_x == 0) {
      printf("Error");
      return 0;
    }
    return (float)delta_y / (float)delta_x;
}
