#ifndef OCCUPANCY_H
#define OCCUPANCY_H

// Typy zajętości (identyfikatory kolizji)
#define OCCUPANCY_EMPTY  0
#define OCCUPANCY_HUNTER 1
#define OCCUPANCY_STAR   2
#define OCCUPANCY_BOSS   3

void Occupancy_Init();
void Occupancy_Update(); // Czyści mapę co klatkę

// Funkcje obsługi siatki (implementacja w occupancy.cpp)
void Occupancy_Mark(int x, int y, int type);
void Occupancy_MarkArea(int x, int y, int w, int h, int type);
int  Occupancy_Check(int x, int y);

#endif