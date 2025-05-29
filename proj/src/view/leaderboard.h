#ifndef _LEADERBORD_H_
#define _LEADERBORD_H_

#include "model/sprite.h"
#include "assets/letters.h"

#define MAX_TOP 10

#define MAX_NAME_CHARS 5

struct leaderboard;
typedef struct leaderboard leaderboard_t;

int get_info_lb(const char* filename, leaderboard_t* entries);
void update_lb(int score, const char* name);
void save_lb(const char* filename) ;
void free_lb();
void main_leaderboard(int score, const char* name);

#endif 
