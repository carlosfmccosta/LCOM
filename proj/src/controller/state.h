#ifndef __STATE_H
#define __STATE_H

typedef enum {
  MAIN_MENU,
  START_GAME,
  IN_GAME,
  GO_TO_PAUSE_MENU,
  PAUSE_MENU,
  CONTINUE_GAME,
  GO_TO_LEADERBOARD,
  GO_TO_MAIN_MENU,
  LEADERBOARD,
  GAME_OVER,
  WRITE_NAME,
  EXIT
} state_t;

#endif //__STATE_H
