#ifndef SWALLOW_H
#define SWALLOW_H
#include "entites.h"
#include "fog.h"

typedef struct {
    Position pos;
    Velocity vel;
    int life;
    int stars;
    float speed;
    int last_dx;
    int last_dy;
    int width;
    char ani_frame_1[6];
    char ani_frame_2[6];
} Swallow;

void Swallow_Init(Swallow* s, int start_x, int start_y, int life);
void Swallow_Reset(Swallow* s);
void Swallow_Update(Swallow* s, int map_width, int map_height,
    int key_w, int key_a, int key_s, int key_d,
    int wind_dx, int wind_dy, Fog* fog);
void Swallow_draw_1(const Swallow* s);
void Swallow_draw_2(const Swallow* s);

#endif
