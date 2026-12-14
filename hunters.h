#ifndef HUNTERS_H
#define HUNTERS_H

#include "entites.h"  
#include "swallow.h"
#include "fog.h"

/* Główna struktura przeciwnika (Huntera).
 * Zawiera zarówno fizykę, jak i parametry rozgrywki (typ, obrażenia).
 */
typedef struct {
    Position pos;       // Aktualna pozycja (float)
    Position start_pos; // Pozycja startowa (do ewentualnego resetu)
    Velocity vel;       // Wektor prędkości (kierunek ruchu)

    int type;           // ID typu (1-5), określa kształt i zachowanie
    int width;          // Szerokość hitbowa
    int height;         // Wysokość hitboxa
    int color;          // ID pary kolorów ncurses

    int damage;         // ILE ŻYCIA ZABIERA (Wymóg: obrażenia zależne od typu)
    int bounces;        // Ile razy może odbić się od ściany, zanim zniknie
    int pause_ticks;    // Licznik klatek pauzy (np. przed Dashem)
    int active;         // Czy hunter jest żywy (1) czy martwy/nieaktywny (0)

    float speed;        // Prędkość poruszania się (float dla płynności)
    int last_dash_time; // Znacznik czasu ostatniego użycia Dasha (dla cooldownu)
} Hunter;

/* Inicjalizuje huntera w danym miejscu i nadaje mu typ */
void Hunter_Init(Hunter* h, int type, int x, int y);



/* Główna logika: ruch, AI, kolizje ze ścianami */
void Hunter_Update(Hunter* h, Swallow* s, int map_width, int map_height,
    int seconds_elapsed, Fog* fog, float wind_dx, float wind_dy);

/* Rysowanie huntera na ekranie */
void Hunter_Draw(const Hunter* h);

/* Ustawia wektor prędkości huntera prosto na gracza (namierzanie) */
void Hunter_LockTrajectory(Hunter* h, Swallow* s);

#endif