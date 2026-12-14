#include "albatros.h"
#include <curses.h>
#include <math.h>
#include <stdlib.h>

#include "boss.h"
#include "config.h"
#include "hunters.h"

extern LevelConfig g_level;    // Dostęp do konfiguracji poziomu (wymiary mapy, mgła)

static const float ALBATROS_SPEED = 1.0f;

/* Pomocnicza: Ogranicza pozycję (Clamp) do granic mapy lub mgły, jeśli jest aktywna */
static void Albatros_ClampToBounds(Albatros* a, Fog* fog) {
    if (g_level.night_fog > 0) {
        // Jeśli mgła jest włączona, granice są zacieśnione (funkcje Fog_...Bound)
        if (a->pos.x < Fog_LeftBound(fog))
            a->pos.x = Fog_LeftBound(fog);

        if (a->pos.x + a->width > Fog_RightBound(fog, g_level.width))
            a->pos.x = Fog_RightBound(fog, g_level.width) - a->width;

        if (a->pos.y < Fog_TopBound(fog))
            a->pos.y = Fog_TopBound(fog);

        if (a->pos.y + a->height > Fog_BottomBound(fog, g_level.height))
            a->pos.y = Fog_BottomBound(fog, g_level.height) - a->height;
    }
    else {
        // Standardowe granice poziomu
        if (a->pos.x < 0) a->pos.x = 0;
        if (a->pos.x + a->width > g_level.width) a->pos.x = g_level.width - a->width;
        if (a->pos.y < 0) a->pos.y = 0;
        if (a->pos.y + a->height > g_level.height) a->pos.y = g_level.height - a->height;
    }
}

/* Inicjalizacja struktury albatrosa */
void Albatros_Init(Albatros* a, int start_x, int start_y) {
    a->pos.x = (float)start_x;
    a->pos.y = (float)start_y;
    a->vel.dx = 0.0f;
    a->vel.dy = 0.0f;
    a->width = 2;   // Szerokość "AA"
    a->height = 1;
    a->active = 0;  // Domyślnie nieaktywny
    a->state = ALBATROS_IDLE;
    a->carried_swallow = NULL;
    a->safe_zone.x = (float)start_x;
    a->safe_zone.y = (float)start_y;
}

/* Pomocnicza: Sprawdzenie kolizji prostokątów (AABB) */
static int AABB_IntersectsRect(int ax, int ay, int aw, int ah,
    int bx, int by, int bw, int bh) {
    return (ax < bx + bw) && (ax + aw > bx) &&
        (ay < by + bh) && (ay + ah > by);
}

/* Znajduje bezpieczne miejsce 5x5 wolne od wrogów (skanuje mapę) */
Position Find_Safe_Zone(Swallow* s, Hunter* hunters, int max_hunters, BossEagle* boss, Fog* fog) {
    const int safe_size = 7;// wielkość bezpiecznego kwadrata - odkległośc od entity
    Position safe = { s->pos.x, s->pos.y };

    // Ustalenie obszaru poszukiwań (z uwzględnieniem mgły)
    int left = (g_level.night_fog > 0 ? Fog_LeftBound(fog) : 1);
    int right = (g_level.night_fog > 0 ? Fog_RightBound(fog, g_level.width) : g_level.width - 1);
    int top = (g_level.night_fog > 0 ? Fog_TopBound(fog) : 1);
    int bottom = (g_level.night_fog > 0 ? Fog_BottomBound(fog, g_level.height) : g_level.height - 1);

    if (right - left < safe_size || bottom - top < safe_size) {
        return safe; // Brak miejsca
    }

    // Pętla skanująca od dołu do góry
    for (int y = bottom - safe_size; y >= top; --y) {
        for (int x = left; x <= right - safe_size; ++x) {
            int is_safe = 1;

            // Sprawdź kolizję z każdym hunterem
            for (int i = 0; i < max_hunters; ++i) {
                if (!hunters[i].active) continue;

                int hx = (int)hunters[i].pos.x;
                int hy = (int)hunters[i].pos.y;

                if (hx < x + safe_size && hx + hunters[i].width > x &&
                    hy < y + safe_size && hy + hunters[i].height > y) {
                    is_safe = 0;
                    break;
                }
            }

            // Sprawdź kolizję z bossem
            if (is_safe && boss->active) {
                int bx = (int)boss->pos.x;
                int by = (int)boss->pos.y;

                if (bx < x + safe_size && bx + boss->width > x &&
                    by < y + safe_size && by + boss->height > y) {
                    is_safe = 0;
                }
            }

            if (is_safe) {
                safe.x = (float)(x + safe_size / 2);
                safe.y = (float)(y + safe_size / 2);
                return safe;
            }
        }
    }
    return safe;
}

/* Sprawdza czy Albatros dotknął Swallowa (Jaskółki) */
int Albatros_ReachedSwallow(Albatros* a, Swallow* s) {
    // zakrąglamy wszystko w dół by nie było niezbierznosci do do HITBOX
    int ax = (int)floorf(a->pos.x);
    int ay = (int)floorf(a->pos.y);
    int bx = (int)floorf(s->pos.x);
    int by = (int)floorf(s->pos.y);
    int bw = s->width;
    int bh = 1;

    return AABB_IntersectsRect(ax, ay, a->width, a->height, bx, by, bw, bh);
}

/* Aktualizuje pozycję jaskółki podczas przenoszenia ("przykleja" ją do albatrosa) */
void Albatros_CarrySwallow(Albatros* a, Swallow* s) {
    if (!a->carried_swallow) return;
    // Wyśrodkowanie w poziomie
    float target_x = a->pos.x + ((float)a->width - (float)s->width) / 2.0f;
    s->pos.x = target_x;
    s->pos.y = a->pos.y;
}

/* Uruchamia procedurę "Taxi": szuka bezpiecznego miejsca i leci po gracza */
void Albatros_CallTaxi(Albatros* a, Swallow* s, Hunter* hunters, int max_hunters,
    BossEagle* boss, Fog* fog) {
    a->state = ALBATROS_TO_PLAYER;
    a->carried_swallow = NULL;

    // Znajdź cel
    a->safe_zone = Find_Safe_Zone(s, hunters, max_hunters, boss, fog);

    int left = (g_level.night_fog > 0 ? Fog_LeftBound(fog) : 1);
    int right = (g_level.night_fog > 0 ? Fog_RightBound(fog, g_level.width) : g_level.width - 1);

    // Spawn po stronie bliższej graczowi
    if (s->pos.x < (left + right) / 2.0f) {
        a->pos.x = (float)(left + 1);
    }
    else {
        a->pos.x = (float)(right - a->width - 1);
    }

    a->pos.y = s->pos.y;

    // Oblicz wektor prędkości do gracza
    float dx = s->pos.x - a->pos.x;
    float dy = s->pos.y - a->pos.y;
    float len = sqrtf(dx * dx + dy * dy);

    if (len > 0.0001f) {
        a->vel.dx = dx / len * ALBATROS_SPEED;
        a->vel.dy = dy / len * ALBATROS_SPEED;
    }
    else {
        a->vel.dx = 0.0f;
        a->vel.dy = 0.0f;
    }

    a->active = 1;
    Albatros_ClampToBounds(a, fog);
}

/* Główna aktualizacja logiki (Maszyna Stanów) */
void Albatros_Update(Albatros* a, Swallow* s, Fog* fog) {
    if (!a->active) return;

    switch (a->state) {
    case ALBATROS_IDLE:
        return;

    case ALBATROS_TO_PLAYER: {
        // 1. Ruch
        a->pos.x += a->vel.dx;
        a->pos.y += a->vel.dy;

        Albatros_ClampToBounds(a, fog);

        // 2. Sprawdzenie czy dotarł
        if (Albatros_ReachedSwallow(a, s)) {
            a->carried_swallow = s;
            a->state = ALBATROS_TO_SAFEZONE;

            // Przelicz wektor prędkości do strefy bezpiecznej
            float dx = a->safe_zone.x - a->pos.x;
            float dy = a->safe_zone.y - a->pos.y;
            float len = sqrtf(dx * dx + dy * dy);
            if (len > 0.0001f) {
                a->vel.dx = dx / len * ALBATROS_SPEED;
                a->vel.dy = dy / len * ALBATROS_SPEED;
            }
            else {
                a->vel.dx = 0.0f;
                a->vel.dy = 0.0f;
            }
        }
        break;
    }

    case ALBATROS_TO_SAFEZONE: {
        // 1. Ruch
        a->pos.x += a->vel.dx;
        a->pos.y += a->vel.dy;

        Albatros_ClampToBounds(a, fog);
        Albatros_CarrySwallow(a, s); // Aktualizuj pozycję pasażera

        // 2. Sprawdzenie czy dotarł do celu (z marginesem błędu)
        float dist_x = a->safe_zone.x - a->pos.x;
        float dist_y = a->safe_zone.y - a->pos.y;
        if (fabsf(dist_x) < 0.5f && fabsf(dist_y) < 0.5f) {
            // Lądowanie
            a->carried_swallow = NULL;
            a->state = ALBATROS_IDLE;

            s->pos.x = a->safe_zone.x;
            s->pos.y = a->safe_zone.y;

            a->vel.dx = 0.0f;
            a->vel.dy = 0.0f;
        }
        break;
    }
    }
}

/* Rysowanie na ekranie */
void Albatros_draw(const Albatros* a)
{
    if (!a->active) return;
    attron(COLOR_PAIR(COLOR_ALBATROSS));
    mvprintw((int)a->pos.y, (int)a->pos.x, "AA");
    attroff(COLOR_PAIR(COLOR_ALBATROSS));
}