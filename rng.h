#ifndef RNG_H
#define RNG_H


// inicjalizacja generatora losowości, jeśli seed == 0 to generowany dynamicznie
void Seed_Generator(unsigned int seed);

// losowa liczba całkowita w przedziale [min, max]
int RNG_Int(int min, int max);

// do odczytu wygenerowanego seeda 
unsigned int RNG_GetSeed();

#endif