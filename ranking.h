#ifndef RANKING_H
#define RANKING_H
#define _CRT_SECURE_NO_WARNINGS
typedef struct {
    char player_name[32];
    int score;
    int stars;
    int time_left;
    int life_remaining;
    int level;
} RankingEntry;

void Ranking_Add(const char* player_name, int stars, int time_left, int life_remaining, int level);
void Ranking_Display(int top_n);
int Ranking_ComputeScore(int stars, int time_used, int life_remaining, int level);

#endif