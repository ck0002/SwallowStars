#ifndef ENTITIES_H
#define ENTITIES_H

/* Maksymalna liczba encji. stała do tablic */
#define MAX_ENTITIES 256

/* Struktura pozycji 2D. Przeniesiona tutaj dla globalnego dostępu. Były błędy jak każdy miał własne bo była zwierznośc nazw */
typedef struct {
    float x;
    float y;
} Position;

/* Struktura wektora prędkości 2D. */
typedef struct {
    float dx;
    float dy;
} Velocity;
/* Nie ma swallow bo to on jest sprawdzającym tak jakby */
typedef enum {
    ENTITY_HUNTER,
    ENTITY_BOSS,
    ENTITY_STAR,
} EntityType;

/* Główna struktura Encji.
 * Zawiera typ, pozycję, wymiary i wskaźnik 'ref' do konkretnej logiki (np. Hunter*).
 */
typedef struct {
    EntityType type;
    Position pos;
    int width;
    int height;
    void* ref; // Wskaźnik do oryginalnej struktury encji ( struct jego)
} Entity;

/* Lista (kontener) przechowująca wskaźniki do wszystkich obiektów. */
typedef struct {
    Entity* list[MAX_ENTITIES];
    int count;
} EntityList;

// Globalna lista encji
extern EntityList g_entities;

// Funkcje zarządzające listą
void EntityList_Init(EntityList* el);
int EntityList_Add(EntityList* el, Entity* e);
void EntityList_Clear(EntityList* el);

#endif