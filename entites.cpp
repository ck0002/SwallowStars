#include "entites.h" 
#include <stdlib.h>

/* Inicjalizuje pustą listę encji (zeruje wskaźniki) */
void EntityList_Init(EntityList* el) {
    el->count = 0;
    for (int i = 0; i < MAX_ENTITIES; i++)
        el->list[i] = NULL;
}

/* Dodaje encję do listy. Zwraca 1 jeśli sukces, 0 jeśli brak miejsca. */
int EntityList_Add(EntityList* el, Entity* e) {
    if (el->count >= MAX_ENTITIES) return 0; // nie udało się
    el->list[el->count++] = e;
    return 1;
}

/* Czyści listę i zwalnia pamięć (free) dla każdego elementu */
void EntityList_Clear(EntityList* el) {
    for (int i = 0; i < el->count; i++) {
        free(el->list[i]);
        el->list[i] = NULL;
    }
    el->count = 0;
}