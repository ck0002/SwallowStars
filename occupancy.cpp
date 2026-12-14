#include "occupancy.h"
#include <string.h> // do memset
#include "level_loader.h"
#include "config.h"

/* * Siatka zajętości (Occupancy Grid).
 * Jest to dwuwymiarowa tablica reprezentująca planszę gry.
 * Każda komórka przechowuje ID typu obiektu, który się w niej znajduje.
 * 0 = puste, >0 = zajęte (np. przez HUNTER, STAR, BOSS).
 * Używamy tablicy statycznej o maksymalnym rozmiarze, by uniknąć ciągłej alokacji.
 */
static int g_grid[MAP_WIDTH_MAX][MAP_HEIGHT_MAX];

extern LevelConfig g_level;

/* Zeruje całą siatkę (ustawia wszystkie pola na 0 - puste) */
void Occupancy_Clear()
{
    // memset jest najszybszym sposobem na wyzerowanie dużej tablicy w C
    memset(g_grid, 0, sizeof(g_grid));
}

/* Inicjalizacja systemu (wywoływana raz na początku) */
void Occupancy_Init()
{
    Occupancy_Clear();
}

/* Aktualizacja siatki (zazwyczaj wywoływana na początku nowej klatki, przed rysowaniem obiektów) */
void Occupancy_Update()
{
    // W każdej klatce czyścimy siatkę i "malujemy" ją na nowo pozycjami obiektów
    Occupancy_Clear();
}

/* Zaznacza pojedynczy punkt (x,y) jako zajęty przez dany typ obiektu */
void Occupancy_Mark(int x, int y, int type)
{
    // Bezpiecznik: sprawdzamy granice tablicy, żeby nie pisać po pamięci poza nią
    if (x >= 0 && x < MAP_WIDTH_MAX && y >= 0 && y < MAP_HEIGHT_MAX) {
        g_grid[x][y] = type;
    }
}

/* Zaznacza prostokątny obszar jako zajęty (np. dla większych obiektów jak Boss) */
void Occupancy_MarkArea(int x, int y, int w, int h, int type)
{
    for (int iy = 0; iy < h; iy++) {
        for (int ix = 0; ix < w; ix++) {
            // Wywołujemy Mark dla każdego punktu wewnątrz prostokąta
            Occupancy_Mark(x + ix, y + iy, type);
        }
    }
}

/* Sprawdza, co znajduje się w danym punkcie (x,y). Zwraca typ obiektu lub 0 (puste). */
int Occupancy_Check(int x, int y)
{
    // Bezpiecznik: jeśli pytamy o współrzędne poza mapą, zwracamy 0 (bezpiecznie)
    if (x >= 0 && x < MAP_WIDTH_MAX && y >= 0 && y < MAP_HEIGHT_MAX) {
        return g_grid[x][y];
    }
    return 0;
}