#ifndef WIND_GUST_H
#define WIND_GUST_H

typedef struct {
   
    float current_dx;
    float current_dy;

    float target_dx;  
    float target_dy;

    float min_speed;
    float max_speed;
    float timer;
    float change_interval;
} WindGust;

void WindGust_Init(WindGust* w, float min_speed, float max_speed);
void WindGust_Update(WindGust* w, float dt);

#endif