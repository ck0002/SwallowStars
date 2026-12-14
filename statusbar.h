#ifndef STATUSBAR_H
#define STATUSBAR_H


typedef struct {
    int life;
    int stars;
    int time_left;
    int level;
    int width;
	int height;
    int speed;
} StatusBar;
extern StatusBar g_statusbar;

void StatusBar_Init(int status_width, int status_height);
//void StatusBar_Render(int life , int stars ,int  time_left ,int  level );
void StatusBar_Draw();
void StatusBar_Update(int life, int stars, int time_left, int level , int speed);
#endif
