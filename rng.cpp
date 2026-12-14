#include "rng.h"
#include <cstdlib>
#include <time.h>

unsigned int RNG_GeneratedSeed = 0;
// Inicjalizacja RNG z podanym seed
void Seed_Generator(unsigned int seed )
{
    if (seed == 0) {
        RNG_GeneratedSeed = (unsigned int)time(NULL); // generowanie dynamiczne
    }
    else {
        RNG_GeneratedSeed = seed;
    }
    srand(RNG_GeneratedSeed);
}

// Losowa liczba całkowita w przedziale [min, max]
int RNG_Int(int min, int max)
{
    return min + (rand() % (max - min + 1));
}

unsigned int RNG_GetSeed()
{
    return RNG_GeneratedSeed;
}