#include "ranking.h"
#include <curses.h>
#include "level_loader.h"
#include <stdio.h>

#define _CRT_SECURE_NO_WARNINGS
extern LevelConfig g_level;

/* * Oblicza wynik końcowy na podstawie statystyk gracza i wag zdefiniowanych w pliku poziomu.
 * Wagi (score_weight) decydują, co jest ważniejsze: czas, gwiazdki czy życie.
 */
int Ranking_ComputeScore(int stars, int time_used, int life_remaining, int level) {
    int score = 0;
    score += stars * g_level.score_weight[0] * 100;
    score += (g_level.level_time - time_used) * g_level.score_weight[1] * 10;
    score += life_remaining * g_level.score_weight[2] * 50;
    score += level * g_level.score_weight[3] * 200;
    return score;
}

/* * Główna funkcja sortująca plik z rankingiem.
 * Działa w 3 krokach:
 * 1. Wczytuje cały plik do pamięci (tablica entries).
 * 2. Sortuje tablicę algorytmem bąbelkowym (Bubble Sort) malejąco wg wyniku.
 * 3. Nadpisuje plik posortowanymi danymi.
 */
void Ranking_Sort() {
    FILE* f = fopen(g_level.ranking_file, "r");
    if (!f) return;

    RankingEntry entries[100];
    int count = 0;
    char line[256];

    // Krok 1: Wczytywanie danych
    while (fgets(line, sizeof(line), f) && count < 100) {
        int result = sscanf(line, "%31[^,],%d,%d,%d,%d,%d",
            entries[count].player_name,
            &entries[count].score,
            &entries[count].stars,
            &entries[count].time_left,
            &entries[count].life_remaining,
            &entries[count].level);

        if (result == 6) {
            count++;
        }
    }
    fclose(f);

    // Krok 2: Sortowanie (Bubble Sort) 
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (entries[j].score < entries[j + 1].score) {
                RankingEntry temp = entries[j];
                entries[j] = entries[j + 1];
                entries[j + 1] = temp;
            }
        }
    }

    // Krok 3: Zapisywanie posortowanych danych
    f = fopen(g_level.ranking_file, "w");
    if (f) {
        for (int i = 0; i < count; i++) {
            fprintf(f, "%s,%d,%d,%d,%d,%d\n",
                entries[i].player_name,
                entries[i].score,
                entries[i].stars,
                entries[i].time_left,
                entries[i].life_remaining,
                entries[i].level);
        }
        fclose(f);
    }
}

/* * Dodaje nowy wpis do rankingu.
 * Najpierw dopisuje go na koniec pliku (append), a potem wywołuje sortowanie,
 * żeby utrzymać porządek w pliku.
 */
void Ranking_Add(const char* player_name, int stars, int time_used, int life_remaining, int level) {
    int score = Ranking_ComputeScore(stars, time_used, life_remaining, level);

    // Dopisz na koniec pliku
    FILE* f = fopen(g_level.ranking_file, "a");
    if (f) {
        fprintf(f, "%s,%d,%d,%d,%d,%d\n", player_name, score, stars, time_used, life_remaining, level);
        fclose(f);
    }

    // Posortuj całość
    Ranking_Sort();
}

/* * Wyświetla TOP N wyników na ekranie używając biblioteki curses.
 * Wczytuje plik i formatuje go w tabelkę.
 */
void Ranking_Display(int top_n) {
    FILE* f = fopen(g_level.ranking_file, "r");
    if (!f) {
        mvprintw(10, 10, "No ranking file found.");
        refresh();
        return;
    }

    mvprintw(5, 10, "=== TOP %d RANKINGS ===", top_n);
    mvprintw(6, 10, "%-20s %10s %6s %6s %6s %6s",
        "Player", "Score", "Stars", "Time", "Life", "Level");
    mvprintw(7, 10, "------------------------------------------------------------");

    char line[256];
    int count = 0;
    int row = 8;

    while (fgets(line, sizeof(line), f) && count < top_n) {
        RankingEntry entry;
        int result = sscanf(line, "%31[^,],%d,%d,%d,%d,%d",
            &entry.player_name,
            &entry.score,
            &entry.stars,
            &entry.time_left,     
            &entry.life_remaining,
            &entry.level);

        if (result == 6) {
            mvprintw(row++, 10, "%-20s %10d %6d %6d %6d %6d",
                entry.player_name, entry.score, entry.stars,
                entry.time_left, entry.life_remaining, entry.level);
            count++;
        }
    }
    fclose(f);
    refresh();
}