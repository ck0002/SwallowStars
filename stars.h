#ifndef STARS_H
#define STARS_H
#include "entites.h"

typedef struct {
    Position pos;
    Position start_pos;
    Velocity vel;
    int collected;
    int lifetime;
} Star;

void Star_Init(Star* star, int start_x, int start_y, int dy);
void Star_Reset(Star* star);
void Star_Update(Star* star, int wind_dx, int map_width, int fog_left, int fog_right, int fog_top, int fog_bottom);
void Star_draw(const Star* star);

#endif
