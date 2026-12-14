#ifndef CONFIG_H
#define CONFIG_H

void Config_Load(const char* filename);
//SEED
const unsigned int DEFAULT_SEED = 12345;
// Życie jaskółki
const int SWALLOW_LIFE_MAX = 10;
const int SWALLOW_LIFE_MIN = 1;

// Prędkość jaskółki
const int SWALLOW_SPEED_MAX = 5;
const int SWALLOW_SPEED_MIN = 1;

// Rozmiar mapy
const int MAP_WIDTH_MAX = 120;
const int MAP_WIDTH_MIN = 10;
const int MAP_HEIGHT_MAX = 30;
const int MAP_HEIGHT_MIN = 10;

// Liczba myśliwych
const int HUNTER_COUNT_MAX = 10;
const int HUNTER_BOUNCES_MAX = 5;




// Liczba gwiazdek
const int STAR_QUOTA_MAX = 50;

// Czas gry
const int LEVEL_TIME_MAX = 600;  // w sekundach
const int LEVEL_TIME_MIN = 30;

// Kolory dla ASCII
const int COLOR_SWALLOW_FULL = 3;
const int COLOR_SWALLOW_MID = 4;
const int COLOR_SWALLOW_LOW = 1;
const int COLOR_HUNTER = 1;
const int COLOR_STAR = 6;
const int COLOR_ALBATROSS = 2;
const int COLOR_BOSS = 5;

// Tick granularity (czas między klatkami w ms)
const int TICK_MS = 50;

// ASCII
const int MAX_ACTORS = 20;  // np. maksymalna liczba ruchomych obiektów na ekranie
const char SYMBOL_STAR = '*';
const char SYMBOL_SWALLOW = '@';
const char SYMBOL_HUNTER = 'H';
const char SYMBOL_BOSS = 'B';
const char SYMBOL_ALBATROSS = 'A';
#endif