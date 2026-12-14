#include "input.h"
#include <curses.h>
#include <ctype.h> 

// Definicja zmiennych globalnych (zadeklarowanych jako extern w input.h)
int g_key_w = 0;
int g_key_a = 0;
int g_key_s = 0;
int g_key_d = 0;
int g_key_o = 0;
int g_key_p = 0;
int g_key_q = 0;
int g_key_i = 0;
static int quit = 0;

/* Inicjalizacja modułu wejścia.
 * Uwaga: Właściwa inicjalizacja ncurses (initscr, keypad, nodelay)
 * powinna odbyć się w Render_Init lub main. Tutaj tylko czyścimy stan.
 */
void Input_Init() {
    quit = 0;
}

/* Główna funkcja aktualizująca stan klawiatury.
 * Wywoływana raz na klatkę gry.
 */
void Input_Update() {
    // 1. Resetujemy flagi - zakładamy, że żaden klawisz nie jest wciśnięty
    g_key_w = 0;
    g_key_a = 0;
    g_key_s = 0;
    g_key_d = 0;
    g_key_o = 0;
    g_key_p = 0;
    g_key_q = 0;
    g_key_i = 0;

    int ch;
    // 2. Pętla odczytuje WSZYSTKIE znaki oczekujące w buforze.
    // Dzięki temu gra reaguje natychmiast i nie "kolejkuje" ruchów.
    while ((ch = getch()) != ERR) {

        // Konwersja na małe litery, żeby 'W' i 'w' działało tak samo
        ch = tolower(ch);

        switch (ch) {
        case 'w': g_key_w = 1; break;
        case 's': g_key_s = 1; break;
        case 'a': g_key_a = 1; break;
        case 'd': g_key_d = 1; break;
        case 'o': g_key_o = 1; break; // Opcje /
        case 'p': g_key_p = 1; break; // Pauza
        case 'i': g_key_i = 1; break; // Taxi (przywołanie albatrosa)
        case 'q':
            g_key_q = 1;
            quit = 1;
            break;


        }
    }
}

/* Zwraca flagę informującą, czy gra powinna zostać zamknięta */
int Input_ShouldQuit() {
    return quit;
}