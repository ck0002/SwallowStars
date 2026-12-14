#include "stars.h"
#include <curses.h>

#include "config.h"
#include "level_loader.h"
#include "occupancy.h"

/* Inicjalizacja gwiazdy. Ustawia pozycję startową i prędkość opadania. */
void Star_Init(Star* star, int start_x, int start_y, int speed)
{
    star->pos.x = (float)start_x;
    star->pos.y = (float)start_y;
    star->vel.dy = speed;
    star->collected = 0;
    star->lifetime = 0;
}

/* Resetuje gwiazdę do pozycji startowej (używane przy restarcie poziomu) */
void Star_Reset(Star* star) {
    star->pos = star->start_pos;
    star->collected = 0;
}

/* Aktualizacja pozycji gwiazdy: grawitacja, wiatr i granice mgły */
void Star_Update(Star* star, int wind_dx, int map_width, int fog_left, int fog_right, int fog_top, int fog_bottom)
{
    if (star->collected) return;
    star->lifetime++;

    // Ruch w pionie (zawsze spada w dół z ustaloną prędkością)
    star->pos.y += star->vel.dy;

    // Ruch w poziomie (wpływ wiatru, osłabiony współczynnikiem 0.25)
    star->pos.x += wind_dx * 0.25f;

    // Pilnowanie granic (mgły) - gwiazda nie znika, tylko "ślizga się" po krawędzi
    if (star->pos.x < fog_left + 1) {
        star->pos.x = fog_left + 1;
    }
    if (star->pos.x > fog_right - 1) {
        star->pos.x = fog_right - 1;
    }

    // Usuń gwiazdę (oznacz jako collected), gdy wyleci poza dół lub górę ekranu
    if (star->pos.y >= fog_bottom || star->pos.y < fog_top) {
        star->collected = 1;
        return;
    }

   
}

/* Rysowanie gwiazdy z animacją mrugania */
void Star_draw(const Star* star) {
    if (star->collected) return;

    int cycle = star->lifetime % 12;

    // 1 tick niewidoczna, ale bardzo rzadko (co 12)
    if (cycle == 11) {
        return;
    }

    int color;

    // 2 ticki "przygaszenia" — miękkie mrugnięcie
    if (cycle == 9 || cycle == 10) {
        color = COLOR_STAR + 1;   // trochę jaśniejszy/ciemniejszy odcień
    }
    else {
        color = COLOR_STAR;           // normalna jasność
    }

    attron(COLOR_PAIR(color));
    mvprintw((int)star->pos.y, (int)star->pos.x, "*");
    attroff(COLOR_PAIR(color));
}