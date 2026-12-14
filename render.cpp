#include "render.h"
#include <curses.h>
#include "config.h"
#include "level_loader.h"

/* Mapuje ID koloru z pliku konfiguracyjnego (int) na stałą ncurses (COLOR_X) */
int Render_GetColor(int color_id) {
    switch (color_id) {
    case 1: return COLOR_RED;
    case 2: return COLOR_GREEN;
    case 3: return COLOR_YELLOW;
    case 4: return COLOR_BLUE;
    case 5: return COLOR_MAGENTA;
    case 6: return COLOR_CYAN;
    case 7: return COLOR_WHITE;
        // Kolory 8-10 to wersje "jasne" (BOLD), ale bazowy kolor zwracamy ten sam
    case 8: return COLOR_RED;
    case 9: return COLOR_GREEN;
    case 10: return COLOR_MAGENTA;
    default: return COLOR_CYAN;
    }
}

/* Sprawdza, czy dany ID koloru wymaga atrybutu pogrubienia (jasności) */
int Render_GetColorAttr(int color_id) {
    if (color_id >= 8 && color_id <= 10) {
        return A_BOLD;  // Jasne kolory
    }
    return A_NORMAL;
}

/* Inicjalizacja biblioteki ncurses i ustawienie terminala w tryb gry */
void Render_Init() {
    initscr();             // Start ncurses
    cbreak();              // Reakcja na klawisze bez czekania na Enter (wyłącz buforowanie linii)
    noecho();              // Nie wyświetlaj wpisywanych znaków na ekranie
    curs_set(0);           // Ukryj migający kursor
    nodelay(stdscr, TRUE); // getch() nie blokuje programu (gra działa w pętli realtime)
    keypad(stdscr, TRUE);  // Włącz obsługę strzałek i F1-F12

    if (has_colors()) {
        start_color();
        // Kolory są definiowane później w Render_ApplyColors, gdy załadujemy config
    }
}

/* Aplikuje kolory z załadowanej struktury g_level do par kolorów ncurses */
void Render_ApplyColors() {
    // 1. Kolory Hunterów (tablica 5 typów)
    for (int i = 0; i < 5; i++) {
        int color = Render_GetColor(g_level.color_hunter_type[i]);
        init_pair(COLOR_HUNTER + i, color, COLOR_BLACK);
    }

    // 2. Kolory Gracza (Jaskółki) - zależne od życia
    init_pair(COLOR_SWALLOW_FULL, Render_GetColor(g_level.color_swallow), COLOR_BLACK);
    init_pair(COLOR_SWALLOW_MID, COLOR_YELLOW, COLOR_BLACK);
    init_pair(COLOR_SWALLOW_LOW, COLOR_RED, COLOR_BLACK);

    // 3. Pozostałe obiekty
    init_pair(COLOR_ALBATROSS, Render_GetColor(g_level.color_albatross), COLOR_BLACK);
    init_pair(COLOR_BOSS, Render_GetColor(g_level.color_boss), COLOR_BLACK);

    // Gwiazdki (zwykła i przygaszona dla efektu mrugania)
    init_pair(COLOR_STAR, Render_GetColor(g_level.color_star), COLOR_BLACK);
    // Uwaga: A_DIM w init_pair może być specyficzne dla implementacji, ale zachowujemy logikę
    init_pair(COLOR_STAR + 1, Render_GetColor(g_level.color_star) | A_DIM, COLOR_BLACK);
}

/* Czyści bufor ekranu (należy wywołać na początku klatki) */
void Render_Clear() {
    erase();
}

/* Wysyła bufor na fizyczny ekran (należy wywołać na końcu klatki) */
void Render_Flush() {
    refresh();
}

/* Sprzątanie po ncurses przy wyjściu z gry */
void Render_Shutdown() {
    endwin(); // Przywraca terminal do normalnego stanu
}