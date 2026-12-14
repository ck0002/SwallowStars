#include "statusbar.h"

#include <string.h>     
#include <curses.h>
#include <stdio.h>
#include "level_loader.h"

extern LevelConfig g_level;

// Globalna instancja paska stanu
StatusBar g_statusbar;

/* Inicjalizacja paska stanu wartościami początkowymi z konfiguracji poziomu */
void StatusBar_Init(int status_width, int status_height)
{
    g_statusbar.width = status_width;
    g_statusbar.height = status_height;
    g_statusbar.life = g_level.swallow_start_life;
    g_statusbar.stars = g_level.star_quota; // Początkowy cel gwiazdek
    g_statusbar.time_left = g_level.level_time;
    g_statusbar.level = g_level.level;
    // Średnia prędkość jako wartość początkowa do wyświetlenia
    g_statusbar.speed = (g_level.swallow_speed_min + g_level.swallow_speed_max) / 2;
}

/* Aktualizacja danych wyświetlanych na pasku (wywoływana co klatkę) */
void StatusBar_Update(int life, int stars, int time_left, int level, int speed)
{
    g_statusbar.life = life;
    g_statusbar.stars = stars; // ile do zdobycia 
    g_statusbar.time_left = time_left;
    g_statusbar.level = level;
    g_statusbar.speed = speed;
}

/* Rysowanie paska stanu pod mapą gry */
void StatusBar_Draw()
{
    // Rysujemy linię pod planszą (height + 1)
    int y = g_level.height + 1;
    char buffer[128];

    // DEBUG - wypisz nazwę gracza na samej górze 
   /* mvprintw(0, 1, "DEBUG: player='%s' len=%d    ",
        g_level.player_name, (int)strlen(g_level.player_name));*/

    // Formatowanie stringa z danymi
    snprintf(buffer, sizeof(buffer), "PLAYER:%s LIFE:%d TO_GET:%d TIME:%d SPEED:%d LVL:%d",
        g_level.player_name,
        g_statusbar.life,
        g_statusbar.stars,
        g_statusbar.time_left,
        g_statusbar.speed,
        g_statusbar.level);

    // Wyświetlenie sformatowanego tekstu
    mvprintw(y, 2, "%s", buffer);
}