#include "level_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define _CRT_SECURE_NO_WARNINGS

LevelConfig g_level;

/* * Pomocnicza funkcja do parsowania list liczb oddzielonych przecinkami.
 * Np. zamienia string "1,5,3" na tablicę intów {1, 5, 3}.
 * Używamy lokalnego bufora 'buf', żeby strtok nie niszczył oryginału.
 */
static void ParseIntList(const char* src, int* out, int max) {
    int i = 0;
    char buf[128];
    // Kopiujemy, bo strtok modyfikuje stringa
    strncpy(buf, src, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;

    char* t = strtok(buf, ",");
    while (t && i < max) {
        out[i++] = atoi(t);     // Konwersja tekstu na liczbę
        t = strtok(NULL, ",");  // Pobranie kolejnego elementu
    }
}

/* * Część 1 przypisywania: Fizyka i parametry gry.
 * Tutaj trafiają: wymiary planszy, obrażenia, czasy, prędkości obiektów.
 */
static void AssignGameParams(const char* key, const char* value) {
    if (!strcmp(key, "width")) g_level.width = atoi(value);
    else if (!strcmp(key, "height")) g_level.height = atoi(value);
    else if (!strcmp(key, "hunter_damage")) g_level.hunter_damage = atoi(value);
    else if (!strcmp(key, "boss_damage")) g_level.boss_damage = atoi(value);
    else if (!strcmp(key, "star_quota")) g_level.star_quota = atoi(value);
    else if (!strcmp(key, "level_time")) g_level.level_time = atoi(value);
    else if (!strcmp(key, "swallow_start_life")) g_level.swallow_start_life = atoi(value);
    else if (!strcmp(key, "swallow_speed_min")) g_level.swallow_speed_min = atoi(value);
    else if (!strcmp(key, "swallow_speed_max")) g_level.swallow_speed_max = atoi(value);
    else if (!strcmp(key, "stars_speed")) g_level.stars_speed = atoi(value);
    else if (!strcmp(key, "hunter_speed")) g_level.hunter_speed = atoi(value);
    else if (!strcmp(key, "friendly_albatross")) g_level.friendly_albatross = atoi(value);
    else if (!strcmp(key, "boss_eagle")) g_level.boss_eagle = atoi(value);
}

/* * Część 2 przypisywania: Hunterzy (wrogowie), ustawienia wizualne i pliki.
 * Tutaj trafiają: konfiguracja spawnowania wrogów, efekty pogodowe (wiatr, mgła),
 * kolory (pojedyncze wartości) i nazwy plików.
 */
static void AssignMiscParams(const char* key, const char* value) {
    if (!strcmp(key, "hunter_count")) g_level.hunter_count = atoi(value);
    else if (!strcmp(key, "hunter_escalate")) g_level.hunter_escalate = atoi(value);
    else if (!strcmp(key, "hunter_escalate_interval")) g_level.hunter_escalate_interval = atoi(value);
    else if (!strcmp(key, "hunter_escalate_bounces")) g_level.hunter_escalate_bounces = atoi(value);
    else if (!strcmp(key, "hunter_escalate_count")) g_level.hunter_escalate_count = atoi(value);
    else if (!strcmp(key, "hunter_spawn_interval")) g_level.hunter_spawn_interval = atoi(value);
    else if (!strcmp(key, "wind_gust_intensity")) g_level.wind_gust_intensity = atoi(value);
    else if (!strcmp(key, "night_fog")) g_level.night_fog = atoi(value);
    else if (!strcmp(key, "ascii_animation")) g_level.ascii_animation = atoi(value);
    else if (!strcmp(key, "color_star")) g_level.color_star = atoi(value);
    else if (!strcmp(key, "color_albatross")) g_level.color_albatross = atoi(value);
    else if (!strcmp(key, "color_boss")) g_level.color_boss = atoi(value);
    else if (!strcmp(key, "color_swallow")) g_level.color_swallow = atoi(value);
    else if (!strcmp(key, "ranking_file")) strncpy(g_level.ranking_file, value, sizeof(g_level.ranking_file) - 1);
}

/* * Router dla list: Sprawdza, czy klucz wymaga wczytania wielu liczb (tablicy).
 * Jeśli tak -> parsuje i zwraca 1.
 * Jeśli nie -> zwraca 0 (sygnał, żeby szukać w zwykłych zmiennych).
 */
static int TryAssignList(const char* key, const char* value) {
    // Sprawdzamy konkretne klucze, które w pliku są listami (np. "4,5")
    if (!strcmp(key, "color_hunter_types")) { ParseIntList(value, g_level.color_hunter_type, 5); return 1; }
    if (!strcmp(key, "score_weight")) { ParseIntList(value, g_level.score_weight, 4); return 1; }
    if (!strcmp(key, "hunter_type")) { ParseIntList(value, g_level.hunter_type, 2); return 1; }
    return 0;
}

int LevelLoader_Load(const char* filename) {
    // Wyzeruj całą strukturę przed wczytaniem, żeby nie było śmieci z pamięci
    memset(&g_level, 0, sizeof(LevelConfig));

    // Załóżmy, że nazwa pliku to "levelX.txt", wyciągamy X jako numer poziomu
    g_level.level = filename[5] - '0';

    FILE* f = fopen(filename, "r");
    if (!f) return -1; // Błąd otwarcia pliku

    char line[256], key[64], val[128];

    // Główna pętla czytająca plik linia po linii
    while (fgets(line, sizeof(line), f)) {
        // Pomiń puste linie i komentarze (zaczynające się od #)
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;

        // Parsowanie linii: szukamy formatu KLUCZ=WARTOŚĆ
        // %63[^=] czyta do znaku '=', %127s czyta resztę jako string
        if (sscanf(line, "%63[^=]=%127s", key, val) == 2) {

            // Usuwamy białe znaki (enter, nowa linia) z końca wartości
            val[strcspn(val, "\r\n")] = 0;

            // Najpierw sprawdzamy czy to lista (np. "1,2"), jak nie, to zwykła zmienna
            if (!TryAssignList(key, val)) {
                AssignGameParams(key, val); // Fizyka/Gra
                AssignMiscParams(key, val); // Reszta
            }
        }
    }
    fclose(f);

    // Ustawienie domyślnego ratio terminala
    g_level.ratio = 0.5f;

    // DEBUG - zapisz wczytane kluczowe wartości do pliku, żeby sprawdzić czy działa
    FILE* dbg = fopen("loader_debug.txt", "w");
    if (dbg) {
        fprintf(dbg, "hunter_spawn_interval=%d\n", g_level.hunter_spawn_interval);
        fprintf(dbg, "hunter_count=%d\n", g_level.hunter_count);
        fprintf(dbg, "width=%d\n", g_level.width);
        fclose(dbg);
    }
    return 1;
}