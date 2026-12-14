#include "fog.h"
#include <curses.h>
#include "level_loader.h"

extern LevelConfig g_level;

void Fog_Init(Fog* fog) {
    fog->runtime_fog = 0;
    fog->fog_timer = 0.0f;
}

/* Aktualizacja logiki mgły (wywoływana co klatkę) */
void Fog_Update(Fog* fog, float dt) {
    // Jeśli w pliku konfiguracyjnym night_fog=0, mgła nie działa
    if (g_level.night_fog == 0) return;

    if (fog->runtime_fog < g_level.night_fog) {
        fog->fog_timer += dt;

        // Zmień 10.0f na inną wartość, jeśli chcesz szybciej/wolniej (czas w sekundach)
        if (fog->fog_timer >= 10.0f) {
            fog->runtime_fog++;
            fog->fog_timer = 0.0f;
        }
    }
}

/* Rysowanie mgły na ekranie */
void Fog_Draw(Fog* fog, int map_width, int map_height) {
    if (g_level.night_fog == 0 || fog->runtime_fog == 0) return;

    int level = fog->runtime_fog;

    // Rysuj mgłę jako '#' od każdej ściany
    // level=1: jedna warstwa, level=2: dwie warstwy itd.
    for (int i = 0; i < level; i++) {

        // Górna mgła
        for (int x = 1; x < map_width - 1; x++) {
            mvaddch(1 + i, x, '#');
        }

        // Dolna mgła
        for (int x = 1; x < map_width - 1; x++) {
            mvaddch(map_height - 2 - i, x, '#');
        }

        // Lewa mgła
        for (int y = 1; y < map_height - 1; y++) {
            mvaddch(y, 1 + i, '#');
        }

        // Prawa mgła
        for (int y = 1; y < map_height - 1; y++) {
            mvaddch(y, map_width - 2 - i, '#');
        }
    }
}

/* Funkcje określające granice obszaru gry (zacieśniają się wraz z mgłą) */

int Fog_LeftBound(Fog* fog) {
    return 1 + fog->runtime_fog;
}

int Fog_RightBound(Fog* fog, int w) {
    return w - 1 - fog->runtime_fog;
}

int Fog_TopBound(Fog* fog) {
    return 1 + fog->runtime_fog;
}

int Fog_BottomBound(Fog* fog, int h) {
    return h - 1 - fog->runtime_fog;
}