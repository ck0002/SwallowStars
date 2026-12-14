#include "wind_gust.h"
#include "rng.h" 
#include "level_loader.h"

extern LevelConfig g_level;

/* Inicjalizacja systemu wiatru. Ustawia wektory na zero i definiuje limity. */
void WindGust_Init(WindGust* w, float min_speed, float max_speed) {
    w->current_dx = 0.0f;
    w->current_dy = 0.0f;
    w->target_dx = 0.0f; // Cel, do którego dążymy
    w->target_dy = 0.0f;

    w->min_speed = min_speed;
    w->max_speed = max_speed;
    w->timer = 0.0f;
    w->change_interval = 10.0f; // Czas w sekundach między zmianami kierunku
}

/* Aktualizacja symulacji wiatru.
 * Zamiast nagle zmieniać wartość, płynnie dąży do celu (Interpolacja).
 * Tak jak było wymagane w założeniach programu .?
 */
void WindGust_Update(WindGust* w, float dt) {
    // Jeśli wiatr wyłączony w pliku poziomu, zerujemy i wychodzimy
    if (g_level.wind_gust_intensity == 0) {
        w->current_dx = 0;
        w->current_dy = 0;
        return;
    }

    w->timer += dt;

    // 1. Wybór nowego celu (Target) co 10 sekund
    if (w->timer >= w->change_interval) {
        w->timer = 0.0f;

        // Losuj wektor kierunkowy (-1.0 do 1.0)
        float rand_x = (RNG_Int(-100, 100) / 100.0f);
        float rand_y = (RNG_Int(-100, 100) / 100.0f);

        // Skaluj przez intensywność zdefiniowaną w pliku poziomu
        w->target_dx = rand_x * g_level.wind_gust_intensity;
        w->target_dy = rand_y * g_level.wind_gust_intensity;

        // Ogranicz siłę wiatru do maksymalnej dopuszczalnej prędkości (Clamp) max_speed ustaliłem ( plus minus) tak by wiatr nie utrudnił / uniemożliwuł normane poruszanie sie 
        if (w->target_dx > w->max_speed) w->target_dx = w->max_speed;
        if (w->target_dx < -w->max_speed) w->target_dx = -w->max_speed;
        if (w->target_dy > w->max_speed) w->target_dy = w->max_speed;
        if (w->target_dy < -w->max_speed) w->target_dy = -w->max_speed;
    }

    // 2. Płynna zmiana (Interpolacja liniowa )
    // Zamiast przypisać current = target, przesuwamy current w stronę target małymi krokami.

    float smooth_factor = 2.0f * dt; // Określa jak szybko wiatr zmienia siłę

    // Interpolacja dla osi X
    if (w->current_dx < w->target_dx) {
        w->current_dx += smooth_factor;
        // Zabezpieczenie przed "przestrzeleniem" wartości docelowej
        if (w->current_dx > w->target_dx) w->current_dx = w->target_dx;
    }
    else {
        w->current_dx -= smooth_factor;
        if (w->current_dx < w->target_dx) w->current_dx = w->target_dx;
    }

    // Interpolacja dla osi Y
    if (w->current_dy < w->target_dy) {
        w->current_dy += smooth_factor;
        if (w->current_dy > w->target_dy) w->current_dy = w->target_dy;
    }
    else {
        w->current_dy -= smooth_factor;
        if (w->current_dy < w->target_dy) w->current_dy = w->target_dy;
    }
}