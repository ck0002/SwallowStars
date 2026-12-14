#ifndef BOSS_H
#define BOSS_H
#include "entites.h"
#include "swallow.h"

typedef struct {
    Position pos;
    Velocity vel;
    float speed;
    int active;
    int width;
    int height;
    int ticks_since_speedup;
} BossEagle;

void Boss_Init(BossEagle* b);
void Boss_Update(BossEagle* b, Swallow* s, int map_width, int map_height , Fog* fog , int wind_dx, int wind_dy);
void Boss_Draw(const BossEagle* b);
void Boss_OnHitPlayer(BossEagle* b);

#endif
