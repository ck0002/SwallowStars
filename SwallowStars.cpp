#include <iostream>

#include "gameloop.h"
#include <stdio.h>

// Jedyna funkcja main w całym projekcie
int main(int argc, char** argv)
{
    // Domyślnie NULL -> to sygnał dla Game_Init, żeby pokazać menu
    const char* level = NULL;

    // Jeśli podano argument (np. ./game level2.txt), użyj go
    if (argc > 1) {
        level = argv[1];
    }

    Game_Init(level);
    Game_Run();
    Game_Shutdown();

    return 0;
}