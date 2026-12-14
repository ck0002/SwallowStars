#include "hunters.h"
#include <stdlib.h>     
#include <curses.h>
#include <math.h>      
#include "level_loader.h"
#include "swallow.h"
#include "fog.h"
#include "hunters_types.h"
#include "occupancy.h"

extern LevelConfig g_level;

/* Inicjalizacja łowcy: ustawia typ, pozycję i resetuje wektory ruchu */
void Hunter_Init(Hunter* h, int type, int start_x, int start_y) {
    Hunter_ApplyType(h, type); // Funkcja z hunters_types.h
    h->pos.x = start_x;
    h->pos.y = start_y;
    h->active = 1;
    h->pause_ticks = 0;
    h->vel.dx = 0;
    h->vel.dy = 0;
    h->speed = 1.0f;
    // Ustawienie na -20 pozwala na Dash natychmiast po starcie (jeśli warunki spełnione)
    h->last_dash_time = -20;
}

/* Oblicza aktualną prędkość łowcy, która rośnie wraz z czasem gry (Eskalacja) */
float Hunter_GetCurrentSpeed(int seconds_elapsed) {
    float base_speed = g_level.hunter_speed;

    // Jeśli mechanika eskalacji jest włączona w configu
    if (g_level.hunter_escalate > 0) {
        // Zwiększ prędkość o 1.0 co każde tyle ile w pliku txt
        int speed_increase = seconds_elapsed / g_level.hunter_escalate_interval;
        return base_speed + (float)speed_increase;
    }

    return base_speed;
}

/* Ustawia wektor prędkości łowcy bezpośrednio na jaskółkę (Gracza) */
void Hunter_LockTrajectory(Hunter* h, Swallow* s) {
    float dx = s->pos.x - h->pos.x;
    float dy = s->pos.y - h->pos.y;
    float len = sqrt(dx * dx + dy * dy);

    if (len > 0) {
        // Normalizacja wektora * prędkość
        h->vel.dx = (dx / len) * h->speed;
        h->vel.dy = (dy / len) * h->speed;
    }
}

/* Symulacja przyszłości: Sprawdza, czy przy obecnym torze lotu Hunter minie gracza.
 * check_ticks: jak daleko w przyszłość (w klatkach) sprawdzamy.
 * Zwraca 1 (prawda) jeśli minie cel o więcej niż 5 jednostek.
 */
int Hunter_WillMiss(Hunter* h, Swallow* s, int check_ticks) {
    float min_dist = 999999.0f;



    // Pętla symulująca ruch obu obiektów klatka po klatce
    for (int t = 1; t <= check_ticks; ++t) {
        float hx = h->pos.x + h->vel.dx * t;
        float hy = h->pos.y + h->vel.dy * t;
        float sx = s->pos.x + s->vel.dx * t;
        float sy = s->pos.y + s->vel.dy * t;

        float dx = hx - sx;
        float dy = hy - sy;
        float dist = sqrt(dx * dx + dy * dy);

        if (dist < min_dist) min_dist = dist;
        // Jeśli w którymś momencie jest bardzo blisko (< 1.0), to trafi -> return 0
        if (dist < 1.0f) return 0;
    }

    // Jeśli najmniejszy dystans w symulacji był > 5.0, to znaczy że "spudłuje"
    return (min_dist > 5.0f);
}

/* Wykonuje szybki zryw (Dash) w stronę gracza (3x prędkość) */
void Hunter_Dash(Hunter* h, Swallow* s) {
    float dx = s->pos.x - h->pos.x;
    float dy = s->pos.y - h->pos.y;
    float len = sqrt(dx * dx + dy * dy);

    if (len > 0) {
        h->vel.dx = (dx / len) * h->speed * 3.0f;
        h->vel.dy = (dy / len) * h->speed * 3.0f;
    }
}

/* Główna pętla aktualizacji łowcy: Ruch, Kolizje, Logika AI (Dash) */
//void Hunter_Update(Hunter* h, Swallow* s, int map_width, int map_height,
//    int seconds_elapsed, Fog* fog, float wind_dx, float wind_dy)
//{
//    if (!h->active) return;
//
//    h->speed = Hunter_GetCurrentSpeed(seconds_elapsed);
//
//    // Obsługa pauzy (np. po dashu)
//    if (h->pause_ticks > 0) {
//        h->pause_ticks--;
//        return;
//    }
//
//    // Logika decyzyjna Dasha
//    static int check_counter = 0; // Wspólny licznik dla wszystkich hunterów
//    if (check_counter++ % 10 == 0) { // Sprawdzaj co 10 wywołań (optymalizacja)
//        int time_since_dash = seconds_elapsed - h->last_dash_time;
//
//        // Warunki: minęło 20s OD OSTATNIEGO DASHA i symulacja pokazuje, że spudłujemy
//        if (time_since_dash >= 20 && Hunter_WillMiss(h, s, 30)) {
//            h->pause_ticks = 5; // Krótkie zatrzymanie przed skokiem
//            Hunter_Dash(h, s);
//            h->last_dash_time = seconds_elapsed;
//            return;
//        }
//    }
//
//    // Aplikacja ruchu + wpływ wiatru (30%)
//    h->pos.x += h->vel.dx + wind_dx * 0.3f;
//    h->pos.y += h->vel.dy + wind_dy * 0.3f;
//
//    // Pobranie granic (uwzględnia mgłę)
//    int left = Fog_LeftBound(fog);
//    int right = Fog_RightBound(fog, map_width);
//    int top = Fog_TopBound(fog);
//    int bottom = Fog_BottomBound(fog, map_height);
//
//    int hit_wall = 0;
//
//
//
//    // Obsługa kolizji ze ścianami (odbicia)
//    if (h->pos.x < left + 1) {
//        h->pos.x = left + 1;
//        h->vel.dx *= -1;
//        hit_wall = 1;
//    }
//    if (h->pos.x + h->width > right - 1) {
//        h->pos.x = right - 1 - h->width;
//        h->vel.dx *= -1;
//        hit_wall = 1;
//    }
//    if (h->pos.y < top + 1) {
//        h->pos.y = top + 1;
//        h->vel.dy *= -1;
//        hit_wall = 1;
//    }
//    if (h->pos.y + h->height > bottom) {
//        h->pos.y = bottom - 1 - h->height;
//        h->vel.dy *= -1;
//        hit_wall = 1;
//    }
//
//    // Redukcja odbić (życia) huntera
//    if (hit_wall) {
//        if (h->bounces > 0) {
//            h->bounces--;
//        }
//        else {
//            h->active = 0; // Zniszcz huntera po wyczerpaniu odbić
//        }
//    }
//
//    // Oznaczanie zajętości pola na mapie (dla kolizji z graczem)
//    for (int iy = 0; iy < h->height; iy++) {
//        for (int ix = 0; ix < h->width; ix++) {
//            Occupancy_Mark((int)h->pos.x + ix, (int)h->pos.y + iy, OCCUPANCY_HUNTER);
//        }
//    }
//}
void Hunter_GetFogBounds(Fog* fog, int map_width, int map_height,
    int* left, int* right, int* top, int* bottom)
{
    *left = Fog_LeftBound(fog);
    *right = Fog_RightBound(fog, map_width);
    *top = Fog_TopBound(fog);
    *bottom = Fog_BottomBound(fog, map_height);
}
int Hunter_HandleWallCollision(Hunter* h, int left, int right, int top, int bottom)
{
    int hit = 0;

    // Kolizje poziome
    if (h->pos.x < left + 1) {
        h->pos.x = left + 1;
        h->vel.dx *= -1;
        hit = 1;
    }
    if (h->pos.x + h->width > right - 1) {
        h->pos.x = right - 1 - h->width;
        h->vel.dx *= -1;
        hit = 1;
    }

    // Kolizje pionowe
    if (h->pos.y < top + 1) {
        h->pos.y = top + 1;
        h->vel.dy *= -1;
        hit = 1;
    }
    if (h->pos.y + h->height > bottom - 1) {
        h->pos.y = bottom - 1 - h->height;
        h->vel.dy *= -1;
        hit = 1;
    }

    return hit;
}
void Hunter_MarkOccupancy(Hunter* h)
{
    for (int iy = 0; iy < h->height; iy++) {
        for (int ix = 0; ix < h->width; ix++) {
            Occupancy_Mark((int)h->pos.x + ix, (int)h->pos.y + iy, OCCUPANCY_HUNTER);
        }
    }
}

void Hunter_Update(Hunter* h, Swallow* s, int map_width, int map_height,
    int seconds_elapsed, Fog* fog, float wind_dx, float wind_dy)
{
    if (!h->active) return;

    h->speed = Hunter_GetCurrentSpeed(seconds_elapsed);

    // Obsługa pauzy (np. po dashu)
    if (h->pause_ticks > 0) {
        h->pause_ticks--;
        return;
    }

    // Logika decyzyjna Dasha
    static int check_counter = 0;
    if (check_counter++ % 10 == 0) {
        int time_since_dash = seconds_elapsed - h->last_dash_time;

        if (time_since_dash >= 20 && Hunter_WillMiss(h, s, 30)) {
            h->pause_ticks = 5;
            Hunter_Dash(h, s);
            h->last_dash_time = seconds_elapsed;
            return;
        }
    }

    // Aplikacja ruchu + wpływ wiatru (30%)
    h->pos.x += h->vel.dx + wind_dx * 0.3f;
    h->pos.y += h->vel.dy + wind_dy * 0.3f;

    // Pobranie granic (uwzględnia mgłę)
    int left, right, top, bottom;
    Hunter_GetFogBounds(fog, map_width, map_height,
        &left, &right, &top, &bottom);

    // Obsługa kolizji ze ścianami + odbicia
    int hit_wall = Hunter_HandleWallCollision(h, left, right, top, bottom);

    // Redukcja odbić (życia) huntera
    if (hit_wall) {
        if (h->bounces > 0) h->bounces--;
        else h->active = 0;
    }

    // Oznaczanie zajętości pola
    Hunter_MarkOccupancy(h);
}
/* Rysowanie łowcy na ekranie */
void Hunter_Draw(const Hunter* h) {
    if (!h->active) return;

    attron(COLOR_PAIR(h->color));

    for (int y = 0; y < h->height; y++) {
        for (int x = 0; x < h->width; x++) {
            mvaddch((int)h->pos.y + y, (int)h->pos.x + x, 'H');
        }
    }

    attroff(COLOR_PAIR(h->color));

    // Wyświetlanie licznika pozostałych odbić
    if (h->bounces >= 0) {
        mvprintw((int)h->pos.y, (int)h->pos.x + h->width + 1, "%d", h->bounces);
    }
}