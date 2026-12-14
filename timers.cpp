#include "timers.h"
#include <stdint.h> 

/* Zeruje licznik. Wywołaj to przy starcie gry lub resetowaniu poziomu. */
void Timer_Init(Timer* t)
{
    t->elapsed_ms = 0;
    t->last_tick_ms = 0;
}

/* Aktualizuje wewnętrzny zegar o czas, jaki minął od ostatniej klatki (delta_ms). */
void Timer_Update(Timer* t, uint32_t delta_ms)
{
    t->elapsed_ms += delta_ms;
}

/* Sprawdza, czy minął zadany interwał (np. 1000ms dla 1 sekundy).
 * Zwraca 1 (TRUE) jeśli czas minął, 0 (FALSE) jeśli trzeba czekać.
 */
int Timer_Elapsed(Timer* t, uint32_t interval_ms)
{
    // Sprawdzamy różnicę między obecnym czasem a ostatnim "tyknięciem"
    if (t->elapsed_ms - t->last_tick_ms >= interval_ms)
    {
        /* WAŻNE: Dodajemy interval_ms zamiast przypisywać t->elapsed_ms.
           Dzięki temu, jeśli gra się zatnie i minie np. 1.5 interwału,
           nadmiarowe 0.5 zostanie zachowane na poczet kolejnego cyklu.
           Zapobiega to "pływaniu" czasu (time drift). */
        t->last_tick_ms += interval_ms;
        return 1;  // Wykonaj akcję
    }
    return 0; // Jeszcze nie minął czas
}