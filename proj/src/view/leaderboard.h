#ifndef _LEADERBORD_H_
#define _LEADERBORD_H_

#include "model/sprite.h"
#include "assets/letters.h"
#include "write_name.h"

#define MAX_TOP 10

typedef struct {
    int points;
    char* name;
}leaderboard_t;

static int players=0;
leaderboard_t entries[MAX_TOP];

int get_info_lb(const char* filename, leaderboard_t* entries);
void update_lb(int score, const char* name);
void save_lb(const char* filename) ;
void free_lb();
void main_leaderboard(int score, const char* name);

#endif 
