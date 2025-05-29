#include "leaderboard.h"
#include <stdlib.h>

struct leaderboard {
    int points;
    char* name;
};

leaderboard_t entries[MAX_TOP];

static int players=0;

int get_info_lb(const char* filename, leaderboard_t* entries) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: %d (%s)\n", errno, strerror(errno));
        return 1;
    }

    char name_len[MAX_NAME_CHARS];
    int points;

    while (fscanf(file, "%d %s", &points, name_len) == 2) {
        entries[players].points = points;
        entries[players].name = malloc(strlen(name_len) + 1);
        if (entries[players].name) {
            strcpy(entries[players++].name, name_len);
        }
    }

    fclose(file);
    return 0;  
}

int compare_desc(const void* a, const void* b) {
    leaderboard_t* l1 = (leaderboard_t*)a;
    leaderboard_t* l2 = (leaderboard_t*)b;
    return l2->points - l1->points; 
}

void update_lb(int score, const char* name) {
    if (players == MAX_TOP) {
        if (score <= entries[players - 1].points) {
            return;
        } else {
            free(entries[players - 1].name); 
            entries[players - 1].points = score;
            entries[players - 1].name = malloc(strlen(name) + 1);
            strcpy(entries[players - 1].name, name);
        }
    } else {
        entries[players].points = score;
        entries[players].name = malloc(strlen(name) + 1);
        strcpy(entries[players].name, name);
        players++;
    }

    qsort(entries, players, sizeof(leaderboard_t), compare_desc);
}

void save_lb(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error writing leaderboard\n");
        return;
    }

    for (int i = 0; i < players; i++) {
        fprintf(file, "%d %s\n", entries[i].points, entries[i].name);
    }

    fclose(file);
}

void free_lb() {
    for (int i = 0; i < players; i++) {
        free(entries[i].name);
    }
}

void main_leaderboard(int score, const char* name){
    if(get_info_lb("/home/lcom/labs/proj/src/assets/leaderboard.txt", entries)) return;
    update_lb(score, name);
    save_lb("/home/lcom/labs/proj/src/assets/leaderboard.txt");
    free_lb();
}
