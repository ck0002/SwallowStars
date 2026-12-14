#include "hunters_types.h"
#include "config.h"
#include "hunters.h"
#include "level_loader.h" 

// Dostęp do globalnej konfiguracji poziomu (żeby pobrać mnożnik)
extern LevelConfig g_level;

void Hunter_ApplyType(Hunter* h, int type)
{
    h->type = type;

    // Pobieramy mnożnik obrażeń z pliku (np. 1 dla łatwego, 2 dla trudnego poziomu)
    int dmg_multiplier = g_level.hunter_damage;
    if (dmg_multiplier < 1) dmg_multiplier = 1; // Zabezpieczenie przed 0

    switch (type)
    {
    case 1:     // Typ 1 – 2x1
        h->width = 2;
        h->height = 1;
        h->color = COLOR_HUNTER;
        h->damage = 1 * dmg_multiplier; // Baza: 1
        h->bounces = 1;
        break;

    case 2:     // Typ 2 – 2x2
        h->width = 2;
        h->height = 2;
        h->color = COLOR_HUNTER + 1;
        h->damage = 1 * dmg_multiplier; // Baza: 1
        h->bounces = 2;
        break;

    case 3:     // Typ 3 – 1x3
        h->width = 1;
        h->height = 3;
        h->color = COLOR_HUNTER + 2;
        h->damage = 1 * dmg_multiplier; // Baza: 1
        h->bounces = 3;
        break;

    case 4:     // Typ 4 – 3x1
        h->width = 3;
        h->height = 1;
        h->color = COLOR_HUNTER + 3;
        h->damage = 2 * dmg_multiplier; // Baza: 2 (Mocniejszy)
        h->bounces = 3;
        break;

    case 5:     // Typ 5 – 1x2
        h->width = 1;
        h->height = 2;
        h->color = COLOR_HUNTER + 4;
        h->damage = 3 * dmg_multiplier; // Baza: 3 (Zabójczy)
        h->bounces = 3;
        break;

    default:
        h->width = 1;
        h->height = 1;
        h->color = COLOR_HUNTER;
        h->damage = 1 * dmg_multiplier;
        h->bounces = 1;
        break;
    }
}