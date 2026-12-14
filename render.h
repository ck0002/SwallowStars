#ifndef RENDER_H
#define RENDER_H

// Inicjalizacja systemu graficznego (ncurses, kolory, tryb klawiatury)
void Render_Init();
int Render_GetColor(int color_id);
int Render_GetColorAttr(int color_id);
void Render_ApplyColors();  // Wywołaj po wczytaniu levelu
// Wyczyszczenie bufora ekranu (przygotowanie do rysowania nowej klatki)
void Render_Clear();

// Przeniesienie bufora na ekran (fizyczne wyświetlenie zmian)
void Render_Flush();

// Zamknięcie trybu graficznego i przywrócenie terminala
void Render_Shutdown();

#endif