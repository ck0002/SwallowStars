# SwallowStars

A terminal arcade game in C++ built on PDCurses. The player steers a swallow that collects stars and avoids hunters. A boss, an albatross, fog and wind gusts make the levels harder.

## Features
- 5 levels loaded from text files (`level1.txt` … `level5.txt`) plus a `config.txt` configuration
- Several enemy types (hunters, albatross, boss) with their own movement rules
- Fog of war and wind gusts that change the movement
- Score ranking and a replay logger
- Code split into more than 25 modules: game loop, input, rendering, map occupancy, RNG, timers, status bar

## Build
Open `SwallowStars.sln` in Visual Studio and build the project. PDCurses (`include/`, `lib/pdcurses.lib`) is bundled with the repository.

## Tech
C++, PDCurses, Visual Studio
