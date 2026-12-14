#include "boss.h"
#include <curses.h>
#include <math.h>      
#include "config.h"
#include "level_loader.h"
#include "rng.h"

extern LevelConfig g_level;

/* Inicjalizacja bossa. Ustawia go w lewym górnym rogu, jeśli jest włączony w configu. */
void Boss_Init(BossEagle* b)
{
    if (g_level.boss_eagle == 0) {
        b->active = 0;
        return;
    }
    b->active = 1;
    b->pos.x = 2;
    b->pos.y = 2;
    b->width = 13;      // Boss jest szeroki na 13 znaków "<>====V====<>"
    b->height = 1;
    b->speed = 1.0f;
    b->ticks_since_speedup = 0;
}

/* Resetuje prędkość bossa po trafieniu gracza (mechanika "kary/nagrody") */
void Boss_OnHitPlayer(BossEagle* b) {
    b->speed = 1.0f;
    b->ticks_since_speedup = 0;
}

/* Główna logika AI Bossa */
void Boss_Update(BossEagle* b, Swallow* s, int map_width, int map_height, Fog* fog, int wind_dx, int wind_dy)
{
    if (!b->active) return;

    // 1. Aktualizacja prędkości (sinusoida sprawia, że boss "pulsuje" prędkością)
    static float speed_timer = 0.0f;
    speed_timer += 0.05f;
    b->speed = 1.0f + 0.9f * sinf(speed_timer);

    // 2. Przewidywanie pozycji gracza (Predictive Aiming)
    float predict_time = 5.0f;
    float predict_offset = 2.0f; // losowy margines +-2 jednostek

    // Gdzie gracz będzie za 5 klatek? + element losowy (RNG)   by nie był idealny 
    float predicted_x = s->pos.x + s->vel.dx * predict_time + (RNG_Int(-100, 100) / 100.0f) * predict_offset;
    float predicted_y = s->pos.y + s->vel.dy * predict_time + (RNG_Int(-100, 100) / 100.0f) * predict_offset;

    // Oblicz wektor do przewidzianego punktu
    float dx = predicted_x - b->pos.x;
    float dy = predicted_y - b->pos.y;

    if (dx != 0.0f || dy != 0.0f) {
        // Boss porusza się tylko po przekątnych (ruch jak goniec w szachach, ale w każdym kierunku) zastosowanie tego nie jest idalne jesli chodzi o warunki ale no co trudno 
        float sign_x = (dx >= 0.0f) ? 1.0f : -1.0f;
        float sign_y = (dy >= 0.0f) ? 1.0f : -1.0f;

        // Normalizacja dla ruchu po przekątnej (1 / sqrt(2) ~= 0.707) 
        b->vel.dx = sign_x / sqrt(2);
        b->vel.dy = sign_y / sqrt(2);
    }

    // 3. Aplikacja ruchu (Prędkość + Wiatr *  wpływ wiatru ) 
    b->pos.x += b->vel.dx * b->speed + wind_dx * 0.2f;
    b->pos.y += b->vel.dy * b->speed + wind_dy * 0.2f;

    // 4. Pilnowanie granic mapy (i mgły)
    int left = Fog_LeftBound(fog);
    int right = Fog_RightBound(fog, map_width);
    int top = Fog_TopBound(fog);
    int bottom = Fog_BottomBound(fog, map_height);

    if (b->pos.x < left + 1) {
        b->pos.x = left + 1;
    }
    if (b->pos.x + b->width > right - 1) {
        b->pos.x = right - 1 - b->width;
    }
    if (b->pos.y < top) {
        b->pos.y = top;
    }
    if (b->pos.y >= bottom) {
        b->pos.y = bottom - 1;
    }
}

/* Rysowanie bossa */
void Boss_Draw(const BossEagle* b)
{
    if (!b->active) return;
    attron(COLOR_PAIR(COLOR_BOSS));
    mvprintw((int)b->pos.y, (int)b->pos.x, "<>====V====<>");
    attroff(COLOR_PAIR(COLOR_BOSS));
}