#ifndef FOG_H
#define FOG_H

typedef struct {
    int runtime_fog;    // Aktualny poziom mgły (ile rzędów/kolumn)
    float fog_timer; // Timer do następnego zwiększenia
} Fog;

void Fog_Init(Fog* fog);
void Fog_Update(Fog* fog, float dt);
void Fog_Draw(Fog* fog, int map_width, int map_height);

// Funkcje zwracające granice widocznego obszaru

int Fog_LeftBound(Fog* fog);
int Fog_RightBound(Fog* fog, int w);
int Fog_TopBound(Fog* fog);
int Fog_BottomBound(Fog* fog, int h);

#endif
