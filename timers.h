#ifndef TIMERS_H
#define TIMERS_H

#include <stdint.h>

// licznik czasu
typedef struct {
    uint32_t elapsed_ms;     // ile czasu minęło od startu
    uint32_t last_tick_ms;   // czas ostatniego interwału
} Timer;

// inicjalizacja timera
void Timer_Init(Timer* t);

// aktualizacja timera o delta_ms
void Timer_Update(Timer* t, uint32_t delta_ms);

// sprawdzenie, czy minął określony interwał (np. tick lub spawn)
int Timer_Elapsed(Timer* t, uint32_t interval_ms);

#endif