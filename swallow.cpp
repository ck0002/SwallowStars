#define _CRT_SECURE_NO_WARNINGS
#include "swallow.h"
#include <string.h>     
#include <curses.h>
#include <math.h>      

#include "config.h"
#include "level_loader.h"
#include "fog.h"

extern LevelConfig g_level;

/* Inicjalizacja Jaskółki (Gracza). Ustawia życie, pozycję i klatki animacji. */
void Swallow_Init(Swallow* s, int start_x, int start_y, int life)
{
    s->pos.x = start_x;
    s->pos.y = start_y;
    s->vel.dx = 0;
    s->vel.dy = 0;
    s->life = life;
    s->stars = 0;
    s->width = 5;
    s->last_dx = 0;
    s->last_dy = 0;
    s->speed = (g_level.swallow_speed_min + g_level.swallow_speed_max) / 2.0f;
    // Kopiowanie klatek animacji (wygląd ptaka)
    strncpy(s->ani_frame_1, "/-^-\\", sizeof(s->ani_frame_1));
    strncpy(s->ani_frame_2, "\\-^-/", sizeof(s->ani_frame_2));
}

/* Resetuje stan fizyczny jaskółki (zatrzymuje ją i zeruje gwiazdki) */
void Swallow_Reset(Swallow* s)
{
    s->vel.dx = 0;
    s->vel.dy = 0;
    s->stars = 0;
}

/* Główna logika ruchu Jaskółki: sterowanie, fizyka, wiatr i kolizje ze ścianami */
void Swallow_Update(Swallow* s, int map_width, int map_height,
    int key_w, int key_a, int key_s, int key_d,
    int wind_dx, int wind_dy, Fog* fog)
{
    // 1. Odczyt kierunku z klawiszy
    int dx = 0, dy = 0;
    if (key_w) dy = -1;
    if (key_s) dy = 1;
    if (key_a) dx = -1;
    if (key_d) dx = 1;

    // 2. Mechanizm "pamięci" kierunku (jaskółka nie zatrzymuje się sama)
    if (dx != 0 || dy != 0) {
        s->last_dx = dx;
        s->last_dy = dy;
    }
    else {
        // Jeśli gracz nic nie wciska, leć w ostatnim znanym kierunku
        dx = s->last_dx;
        dy = s->last_dy;
    }

    // 3. Normalizacja wektora i uwzględnienie aspect ratio terminala
    float vx = (float)dx;
    float vy = (float)dy;
    float len = sqrt(vx * vx + vy * vy);
    if (len > 0) {
        vx = vx / len * s->speed;
        vy = vy / len * s->speed * g_level.ratio; // Korekta pionowa dla znaków ASCII
    }
    else {
        vx = 0;
        vy = 0;
    }
    s->vel.dx = vx;
    s->vel.dy = vy;

    // 4. Aktualizacja pozycji (prędkość + wiatr)
    s->pos.x += s->vel.dx + wind_dx * 0.2f;
    s->pos.y += s->vel.dy + wind_dy * 0.2f;

    // 5. Obsługa granic mapy (i mgły) z efektem ODBICIA
    int left = Fog_LeftBound(fog);
    int right = Fog_RightBound(fog, map_width);
    int top = Fog_TopBound(fog);
    int bottom = Fog_BottomBound(fog, map_height);

    // Odbicie od lewej/prawej krawędzi
    if (s->pos.x < left + 1) {
        s->pos.x = left + 1;
        s->vel.dx *= -1;
        s->last_dx *= -1; // Ważne: odwracamy też "pamięć" kierunku
    }
    if (s->pos.x + s->width > right - 1) {
        s->pos.x = right - 1 - s->width;
        s->vel.dx *= -1;
        s->last_dx *= -1;
    }

    // Odbicie od góry/dołu
    if (s->pos.y < top) {
        s->pos.y = top;
        s->vel.dy *= -1;
        s->last_dy *= -1;
    }
    if (s->pos.y >= bottom) {
        s->pos.y = bottom - 1;
        s->vel.dy *= -1;
        s->last_dy *= -1;
    }
}

/* Rysowanie klatki nr 1. Kolor zależy od poziomu życia. */
void Swallow_draw_1(const Swallow* s) {
    int color_pair;
    float life_percent = (float)s->life / (float)g_level.swallow_start_life;

    // Wybór koloru: Zielony -> Żółty -> Czerwony
    if (life_percent > 0.66f) {
        color_pair = COLOR_SWALLOW_FULL;
    }
    else if (life_percent > 0.33f) {
        color_pair = COLOR_SWALLOW_MID;
    }
    else {
        color_pair = COLOR_SWALLOW_LOW;
    }

    attron(COLOR_PAIR(color_pair));
    mvprintw((int)s->pos.y, (int)s->pos.x, s->ani_frame_1);
    attroff(COLOR_PAIR(color_pair));
}

/* Rysowanie klatki nr 2. Używane naprzemiennie dla efektu machania skrzydłami. */
void Swallow_draw_2(const Swallow* s) {
    int color_pair;
    float life_percent = (float)s->life / (float)g_level.swallow_start_life;

    if (life_percent > 0.66f) {
        color_pair = COLOR_SWALLOW_FULL;
    }
    else if (life_percent > 0.33f) {
        color_pair = COLOR_SWALLOW_MID;
    }
    else {
        color_pair = COLOR_SWALLOW_LOW;
    }

    attron(COLOR_PAIR(color_pair));
    mvprintw((int)s->pos.y, (int)s->pos.x, s->ani_frame_2);
    attroff(COLOR_PAIR(color_pair));
}