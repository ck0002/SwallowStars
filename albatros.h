#ifndef ALBATROS_H
#define ALBATROS_H

#include "boss.h"
#include "entites.h"   // Position, Velocity, EntityList, g_entities
#include "swallow.h"   // Swallow
#include "fog.h"       // Fog
#include "hunters.h"
#include "level_loader.h" // g_level

typedef enum {
    ALBATROS_IDLE,
    ALBATROS_TO_PLAYER,
    ALBATROS_TO_SAFEZONE
} AlbatrosState;

typedef struct Albatros {
    Position pos;          // lewy górny róg (float x,y)
    Velocity vel;          // dx, dy (float)
    int width;             // 2 (AA)
    int height;            // 1
    int active;            // 0/1 wzwyż
    AlbatrosState state;
    Swallow* carried_swallow; // wskaźnik do Swallowa, jeśli jest podniesiony
    Position safe_zone;     // docelowe pole bezpieczne (środek 7x7)
} Albatros;

void Albatros_Init(Albatros* a, int start_x, int start_y);
void Albatros_CallTaxi(Albatros* a, Swallow* s, Hunter* hunters, int max_hunters, BossEagle* boss, Fog* fog);
void Albatros_Update(Albatros* a, Swallow* s, Fog* fog);
void Albatros_Draw(const Albatros* a);
int Albatros_IsActive(const Albatros* a);
Position Find_Safe_Zone(Swallow* s, Hunter* hunters, int max_hunters, BossEagle* boss, Fog* fog);
void Albatros_draw(const Albatros* a);
#endif // ALBATROS_H
