#ifndef INPUT_H
#define INPUT_H

// Flagi przycisków (1 = wciśnięty w tej klatce, 0 = nie)
extern int g_key_w;
extern int g_key_a;
extern int g_key_s;
extern int g_key_d;
extern int g_key_o; // Zmniejsz prędkość
extern int g_key_p; // Zwiększ prędkość
extern int g_key_q; // Wyjście (opcjonalnie, bo jest Input_ShouldQuit)
extern int g_key_i; // Taxi (Albatros)

void Input_Init();
void Input_Update();
int  Input_ShouldQuit();

#endif