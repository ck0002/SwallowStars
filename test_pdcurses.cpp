#include <curses.h>

int main() {
    // Inicjalizacja PDCurses
    initscr();             // Start trybu curses
    cbreak();              // Bez buforowania linii
    noecho();              // Nie pokazuj wpisywanych znaków
    keypad(stdscr, TRUE);  // Włącz obsługę klawiszy specjalnych (strzałki itp.)

    printw("PDCurses działa poprawnie!"); // Wyświetl tekst
    refresh();             // Odśwież ekran

    getch();               // Poczekaj na dowolny klawisz

    endwin();              // Zakończ tryb curses
    return 0;
}
