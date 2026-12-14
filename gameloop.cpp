#include "gameloop.h"
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>    
#include <curses.h>
#include <stdlib.h>    
#include "config.h"
#include "input.h"
#include "timers.h"
#include "render.h"
#include "swallow.h"
#include "stars.h"
#include "hunters.h"
#include "fog.h"
#include "boss.h"
#include "rng.h"
#include "level_loader.h"
#include "wind_gust.h"
#include "albatros.h"
#include "statusbar.h"
#include "occupancy.h"
#include "ranking.h"

// --- GLOBALNY STAN GRY ---
static Swallow g_swallow;
static Hunter g_hunters[MAX_HUNTERS];
static Star g_stars[STAR_QUOTA_MAX];
static BossEagle g_boss;
static Albatros g_albatros;
static Fog g_fog;
static WindGust g_wind;
static Timer g_timer;

/* --- LOGIKA SPAWNOWANIA --- */

/* Pomocnicza: Inicjalizuje jednego huntera w wolnym slocie */
static void SpawnSingleHunter(int bounces_bonus) {
    for (int i = 0; i < MAX_HUNTERS; i++) {
        if (!g_hunters[i].active) {
            int side = RNG_Int(0, 3);
            int sx, sy;
            // Logika wyboru krawędzi spawnu
            if (side == 0) { sx = RNG_Int(2, g_level.width - 3); sy = 2; }
            else if (side == 1) { sx = RNG_Int(2, g_level.width - 3); sy = g_level.height - 3; }
            else if (side == 2) { sx = 2; sy = RNG_Int(2, g_level.height - 3); }
            else { sx = g_level.width - 5; sy = RNG_Int(2, g_level.height - 3); }

            int type = g_level.hunter_type[RNG_Int(0, 1)];
            Hunter_Init(&g_hunters[i], type, sx, sy);

            g_hunters[i].bounces += bounces_bonus;
            Hunter_LockTrajectory(&g_hunters[i], &g_swallow);
            return; // Spawn tylko jednego na wywołanie
        }
    }
}

/* Zarządza falami wrogów i eskalacją trudności */
void Spawn_Hunters(int seconds_elapsed) {
    if (g_level.hunter_spawn_interval <= 0) return;
    static int last_spawn_time = -999;

    if (seconds_elapsed > 0 && seconds_elapsed - last_spawn_time >= g_level.hunter_spawn_interval) {
        last_spawn_time = seconds_elapsed;

        // Oblicz poziom trudności na podstawie czasu
        int escalation_level = 0;
        if (g_level.hunter_escalate > 0 && g_level.hunter_escalate_interval > 0) {
            escalation_level = seconds_elapsed / g_level.hunter_escalate_interval;
        }

        // Ile hunterów zespawnować w tej fali
        int count = 1 + escalation_level * g_level.hunter_escalate_count;
        int bonus_bounces = escalation_level * g_level.hunter_escalate_bounces;

        for (int k = 0; k < count; k++) {
            SpawnSingleHunter(bonus_bounces);
        }
    }
}

void Init_Actors() {
    Swallow_Init(&g_swallow, g_level.width / 4, g_level.height / 2, g_level.swallow_start_life);

    // Wstępny spawn hunterów zdefiniowanych w pliku poziomu
    for (int i = 0; i < MAX_HUNTERS; i++) {
        if (i < g_level.hunter_count) {
            Hunter_Init(&g_hunters[i], g_level.hunter_type[i % 2],
                g_level.width - 5, (i * 4) % (g_level.height - 3) + 1);
        }
        else {
            g_hunters[i].active = 0;
        }
    }

    for (int i = 0; i < STAR_QUOTA_MAX; i++) g_stars[i].collected = 1;

    Boss_Init(&g_boss);
    Albatros_Init(&g_albatros, 2, g_level.height - 3);
    Fog_Init(&g_fog);
    WindGust_Init(&g_wind, 1.0f, 5.0f);
    StatusBar_Init(g_level.width, 3);
}

void Spawn_Stars(int tick) {
    if (tick % 2 == 0) { // Co drugą klatkę
        for (int i = 0; i < g_level.star_quota; i++) {
            if (g_stars[i].collected) { // Znajdź nieaktywną gwiazdkę (collected=1 oznacza "do recyklingu")
                int left = Fog_LeftBound(&g_fog);
                int right = Fog_RightBound(&g_fog, g_level.width);
                int top = Fog_TopBound(&g_fog) - 1;

                int spawn_x = RNG_Int(left, right);
                float speed = g_level.stars_speed * (0.5f + RNG_Int(0, 100) / 200.0f);

                Star_Init(&g_stars[i], spawn_x, top, speed);
                break;
            }
        }
    }
}

/* --- LOGIKA KOLIZJI --- */

/* Krok 1: Wypełnij mapę zajętości pozycjami wrogów */
static void UpdateOccupancyMap() {
    Occupancy_Update(); // Czyści siatkę

    // Stars 
    for (int i = 0; i < g_level.star_quota; i++) {
        if (!g_stars[i].collected) {
            Occupancy_Mark((int)g_stars[i].pos.x, (int)g_stars[i].pos.y, OCCUPANCY_STAR);
        }
    }
    // Hunters
    for (int i = 0; i < MAX_HUNTERS; i++) {
        if (g_hunters[i].active)
            Occupancy_MarkArea((int)g_hunters[i].pos.x, (int)g_hunters[i].pos.y,
                g_hunters[i].width, g_hunters[i].height, OCCUPANCY_HUNTER);
    }

    // Boss
    if (g_boss.active)
        Occupancy_MarkArea((int)g_boss.pos.x, (int)g_boss.pos.y,
            g_boss.width, g_boss.height, OCCUPANCY_BOSS);

}

///* Krok 2: Sprawdź czy gracz oberwał (na podstawie mapy zajętości) */
//static void CheckPlayerDamage() {
//    int hit_type = 0;
//
//    // 1. Sprawdzamy na mapie zajętości CZY coś uderzyło
//    for (int i = (int)g_swallow.pos.x; i < (int)(g_swallow.pos.x + g_swallow.width); i++) {
//        int obj = Occupancy_Check(i, (int)g_swallow.pos.y);
//        if (obj != 0) { hit_type = obj; break; }
//    }
//
//    if (hit_type == OCCUPANCY_BOSS) {
//        g_swallow.life -= g_level.boss_damage;
//    }
//    else if (hit_type == OCCUPANCY_HUNTER) {
//        // 2. Znajdujemy KONKRETNEGO huntera, żeby pobrać jego obrażenia
//        int sx = (int)g_swallow.pos.x;
//        int sy = (int)g_swallow.pos.y;
//        int sw = g_swallow.width;
//
//        for (int i = 0; i < MAX_HUNTERS; i++) {
//            if (g_hunters[i].active) {
//                // Sprawdzamy kolizję prostokątów (Gracz vs Hunter[i])
//                int hx = (int)g_hunters[i].pos.x;
//                int hy = (int)g_hunters[i].pos.y;
//
//                if (hx < sx + sw && hx + g_hunters[i].width > sx && hy == sy) {
//                    // Odejmujemy życie zależne od typu huntera
//                    g_swallow.life -= g_hunters[i].damage;
//
//					g_hunters[i].active = 0; // Hunter znika po trafieniu   jesli nie chcemy tego to usunac ta linijke 
//                    break;
//                }
//            }
//        }
//    }
//}
//
///* Krok 3: Sprawdź czy gracz zebrał gwiazdki (kolizja AABB) */
//static void CheckStarCollection() {
//    int sx = (int)g_swallow.pos.x;
//    int sy = (int)g_swallow.pos.y;
//    int sw = g_swallow.width;
//
//    // Sprawdź każdy piksel swallow na mapie occupancy
//    for (int x = sx; x < sx + sw; x++) {
//        int obj = Occupancy_Check(x, sy);
//        if (obj == OCCUPANCY_STAR) {
//            // Znajdź KTÓRA gwiazda to jest
//            for (int i = 0; i < g_level.star_quota; i++) {
//                if (!g_stars[i].collected) {
//                    int star_x = (int)g_stars[i].pos.x;
//                    int star_y = (int)g_stars[i].pos.y;
//
//                    if (star_x == x && star_y == sy) {
//                        g_stars[i].collected = 1;
//                        g_swallow.stars++;
//                        break;
//                    }
//                }
//            }
//        }
//    }
//}

//void Check_Collisions() {
//    UpdateOccupancyMap();
//    CheckPlayerDamage();
//    CheckStarCollection();
//}

static void CheckCollisionsAlongPath(int old_x, int old_y, int new_x, int new_y, int width) {
    // Oblicz różnicę pozycji
    int dx = new_x - old_x;
    int dy = new_y - old_y;

    // Ile kroków musimy sprawdzić
    int steps = (abs(dx) > abs(dy)) ? abs(dx) : abs(dy);
    if (steps == 0) steps = 1;

    // Sprawdź każdą kratkę na trasie
    for (int step = 0; step <= steps; step++) {
        float t = (float)step / (float)steps;
        int check_x = old_x + (int)(dx * t);
        int check_y = old_y + (int)(dy * t);

        // Sprawdź kolizje dla szerokości swallow
        for (int w = 0; w < width; w++) {
            int obj = Occupancy_Check(check_x + w, check_y);

            // STARS
            if (obj == OCCUPANCY_STAR) {
                for (int i = 0; i < g_level.star_quota; i++) {
                    if (!g_stars[i].collected) {
                        int sx = (int)g_stars[i].pos.x;
                        int sy = (int)g_stars[i].pos.y;
                        if (sx == check_x + w && sy == check_y) {
                            g_stars[i].collected = 1;
                            g_swallow.stars++;
                        }
                    }
                }
            }

            // BOSS
            if (obj == OCCUPANCY_BOSS) {
                g_swallow.life -= g_level.boss_damage;
                return; // Zatrzymaj po pierwszym trafieniu
            }

            // HUNTER
            if (obj == OCCUPANCY_HUNTER) {
                for (int i = 0; i < MAX_HUNTERS; i++) {
                    if (g_hunters[i].active) {
                        int hx = (int)g_hunters[i].pos.x;
                        int hy = (int)g_hunters[i].pos.y;

                        if (hx <= check_x + w && hx + g_hunters[i].width > check_x + w && hy == check_y) {
                            g_swallow.life -= g_hunters[i].damage;
                            g_hunters[i].active = 0;
                            return;
                        }
                    }
                }
            }
        }
    }
}

void Check_Collisions() {
    
    static int old_x = 0;
    static int old_y = 0;

    UpdateOccupancyMap();

    // Sprawdzanie kolizje na całej trasie ruchu  
    CheckCollisionsAlongPath(old_x, old_y, (int)g_swallow.pos.x, (int)g_swallow.pos.y, g_swallow.width);

    // Zapisz nową pozycję na następną klatkę
    old_x = (int)g_swallow.pos.x;
    old_y = (int)g_swallow.pos.y;
}
/* --- UPDATE I DRAW --- */

//void Update_All(float dt) {
//    // Debuggerskie sterowanie prędkością (O/P)
//    if (g_key_o && g_swallow.speed > g_level.swallow_speed_min) {
//        g_swallow.speed -= 1.0f;
//        if (g_swallow.speed < g_level.swallow_speed_min) g_swallow.speed = (float)g_level.swallow_speed_min;
//    }
//    if (g_key_p && g_swallow.speed < g_level.swallow_speed_max) {
//        g_swallow.speed += 1.0f;
//        if (g_swallow.speed > g_level.swallow_speed_max) g_swallow.speed = (float)g_level.swallow_speed_max;
//    }
//
//    Fog_Update(&g_fog, dt);
//    WindGust_Update(&g_wind, dt);
//    Swallow_Update(&g_swallow, g_level.width, g_level.height, g_key_w, g_key_a, g_key_s, g_key_d,
//        (int)g_wind.current_dx, (int)g_wind.current_dy, &g_fog);
//
//    Boss_Update(&g_boss, &g_swallow, g_level.width, g_level.height, &g_fog,
//        (int)g_wind.current_dx, (int)g_wind.current_dy);
//
//    for (int i = 0; i < MAX_HUNTERS; i++) {
//        if (g_hunters[i].active)
//            Hunter_Update(&g_hunters[i], &g_swallow, g_level.width, g_level.height,
//                (int)g_timer.elapsed_ms / 1000, &g_fog,
//                g_wind.current_dx, g_wind.current_dy); 
//    }
//
//    for (int i = 0; i < g_level.star_quota; i++) {
//        Star_Update(&g_stars[i], (int)g_wind.current_dx, g_level.width,
//            Fog_LeftBound(&g_fog), Fog_RightBound(&g_fog, g_level.width),
//            Fog_TopBound(&g_fog), Fog_BottomBound(&g_fog, g_level.height));
//    }
//
//    int stars_needed = g_level.star_quota - g_swallow.stars;
//    if (stars_needed < 0) stars_needed = 0;
//
//    StatusBar_Update(g_swallow.life, stars_needed,
//        g_level.level_time - (int)(g_timer.elapsed_ms / 1000),
//        g_level.level, (int)g_swallow.speed);
//}
void Update_SwallowAndBoss(float dt) {
    Swallow_Update(&g_swallow, g_level.width, g_level.height,
        g_key_w, g_key_a, g_key_s, g_key_d,
        (int)g_wind.current_dx, (int)g_wind.current_dy, &g_fog);

    Boss_Update(&g_boss, &g_swallow, g_level.width, g_level.height,
        &g_fog, (int)g_wind.current_dx, (int)g_wind.current_dy);
}
void Update_Hunters() {
    for (int i = 0; i < MAX_HUNTERS; i++) {
        if (g_hunters[i].active)
            Hunter_Update(&g_hunters[i], &g_swallow,
                g_level.width, g_level.height,
                (int)g_timer.elapsed_ms / 1000, &g_fog,
                g_wind.current_dx, g_wind.current_dy);
    }
}
void Update_Stars() {
    for (int i = 0; i < g_level.star_quota; i++) {
        Star_Update(&g_stars[i], (int)g_wind.current_dx, g_level.width,
            Fog_LeftBound(&g_fog),
            Fog_RightBound(&g_fog, g_level.width),
            Fog_TopBound(&g_fog),
            Fog_BottomBound(&g_fog, g_level.height));
    }
}


void Update_All(float dt) {
    if (g_key_o && g_swallow.speed > g_level.swallow_speed_min) {
        g_swallow.speed -= 1.0f;
        if (g_swallow.speed < g_level.swallow_speed_min)
            g_swallow.speed = (float)g_level.swallow_speed_min;
    }
    if (g_key_p && g_swallow.speed < g_level.swallow_speed_max) {
        g_swallow.speed += 1.0f;
        if (g_swallow.speed > g_level.swallow_speed_max)
            g_swallow.speed = (float)g_level.swallow_speed_max;
    }

    Fog_Update(&g_fog, dt);
    WindGust_Update(&g_wind, dt);

    Update_SwallowAndBoss(dt);
    Update_Hunters();
    Update_Stars();

    int stars_needed = g_level.star_quota - g_swallow.stars;
    if (stars_needed < 0) stars_needed = 0;

    StatusBar_Update(
        g_swallow.life,
        stars_needed,
        g_level.level_time - (int)(g_timer.elapsed_ms / 1000),
        g_level.level,
        (int)g_swallow.speed
    );
}

void Draw_All() {
    Render_Clear();
    int w = g_level.width;
    int h_map = g_level.height;
    int h_total = h_map + 3;

    // Rysowanie ramki
    mvhline(0, 0, ACS_HLINE, w);
    mvhline(h_map - 1, 0, ACS_HLINE, w);
    mvhline(h_total - 1, 0, ACS_HLINE, w);
    mvvline(0, 0, ACS_VLINE, h_total);
    mvvline(0, w - 1, ACS_VLINE, h_total);
    mvaddch(0, 0, ACS_ULCORNER); mvaddch(0, w - 1, ACS_URCORNER);
    mvaddch(h_total - 1, 0, ACS_LLCORNER); mvaddch(h_total - 1, w - 1, ACS_LRCORNER);
    mvaddch(h_map - 1, 0, ACS_LTEE); mvaddch(h_map - 1, w - 1, ACS_RTEE);

    Fog_Draw(&g_fog, w, h_map);
    for (int i = 0; i < g_level.star_quota; i++) Star_draw(&g_stars[i]);
    for (int i = 0; i < MAX_HUNTERS; i++) Hunter_Draw(&g_hunters[i]);
    Boss_Draw(&g_boss);

    if ((g_timer.elapsed_ms / 100) % 2 == 0) Swallow_draw_1(&g_swallow);
    else Swallow_draw_2(&g_swallow);

    StatusBar_Draw();
    Albatros_draw(&g_albatros);
    Render_Flush();
}

void Run_Albatros_Sequence() {
    // Sekwencja Taxi (Albatros ratuje gracza)
    Albatros_CallTaxi(&g_albatros, &g_swallow, g_hunters, MAX_HUNTERS, &g_boss, &g_fog);

    while (g_albatros.state != ALBATROS_IDLE) {
        Albatros_Update(&g_albatros, &g_swallow, &g_fog);
        // Pauzuj resztę gry, rysuj tylko przebieg akcji
        Draw_All();
        napms(50);
    }
    g_albatros.active = 0;
    Draw_All();
    napms(500);
}

/* --- INICJALIZACJA I MENU --- */

static int Menu_SelectLevel() {
    clear();
    mvprintw(5, 10, "=== SWALLOW STARS ===");
    mvprintw(7, 10, "Select Level:");
    mvprintw(9, 10, "1. Level 1 (Easy)");
    mvprintw(10, 10, "2. Level 2 (Medium)");
    mvprintw(11, 10, "3. Level 3 (Hard)");
    mvprintw(12, 10, "4. Level 4 (Expert)");
    mvprintw(13, 10, "5. Level 5 (Insane)");
    mvprintw(15, 10, "Enter level number (1-5): ");
    refresh();

    echo();
    char input[3];
    getnstr(input, 2);
    noecho();
    return atoi(input);
}

static void Menu_GetName(int level_num) {
    clear();
    mvprintw(9, 10, "=== LEVEL %d ===", level_num);
    mvprintw(10, 10, "Enter your name: ");
    refresh();

    echo();
    char player_name[32];
    getnstr(player_name, 31);
    noecho();

    strncpy(g_level.player_name, player_name, sizeof(g_level.player_name) - 1);
    g_level.player_name[31] = '\0';
}

void Game_Init(const char* filename) {
	Render_Init(); // To musi być pierwsze incijuje całe ncurses
    Seed_Generator(0);

    char level_filename[32];

    if (filename == NULL) {
        // Brak argumentu -> Pokaż MENU wyboru
        int level_choice = Menu_SelectLevel(); 
        if (level_choice < 1 || level_choice > 5) level_choice = 1;
        snprintf(level_filename, sizeof(level_filename), "level%d.txt", level_choice);
    }
    else {
        // Jest argument -> Użyj podanej nazwy pliku
        strncpy(level_filename, filename, sizeof(level_filename) - 1);
    }

    
    LevelLoader_Load(level_filename);
    Render_ApplyColors();

    // Jeśli wczytano z argumentu, i tak pytamy o imię 
    Menu_GetName(g_level.level);

    Init_Actors();
    Input_Init();
    Occupancy_Init();
    Timer_Init(&g_timer);
}

static void Show_EndScreen(const char* msg) {
    clear();
    int mid_y = g_level.height / 2;
    int mid_x = g_level.width / 2;

    // Prosta ramka i napis na środku
    mvprintw(mid_y - 1, mid_x - 10, "====================");
    mvprintw(mid_y, mid_x - (strlen(msg) / 2), "%s", msg);
    mvprintw(mid_y + 1, mid_x - 10, "====================");

    refresh();
    napms(3000); // Czekaj 3 sekundy
}
/* --- GŁÓWNA PĘTLA --- */

void Game_Run() {
    int ticks = 0;
    while (!Input_ShouldQuit()) {
        // Warunki końca gry (śmierć, czas, wygrana)
        if (g_swallow.life <= 0 || (int)(g_timer.elapsed_ms / 1000) > g_level.level_time) break;
        if (g_swallow.stars >= g_level.star_quota) break;

        // Albatros (Taxi) ma priorytet i zatrzymuje pętlę
        if (g_key_i && g_level.friendly_albatross > 0) {
            Run_Albatros_Sequence();
            g_level.friendly_albatross--;
        }

        Input_Update();
        Spawn_Stars(ticks);
        Spawn_Hunters((int)(g_timer.elapsed_ms / 1000));
        Update_All(0.05f);
        Check_Collisions();
        Draw_All();

        napms(50); // ~20 FPS
        Timer_Update(&g_timer, 50);
        ticks++;
    }
	// Koniec gry - wyświetl ekran końcowy
    const char* end_msg = "GAME OVER";
    if (g_swallow.life <= 0) end_msg = "YOU DIED";
    else if (g_swallow.stars >= g_level.star_quota) end_msg = "VICTORY!";

    Show_EndScreen(end_msg);
    //  ranking
    int time_used = (int)(g_timer.elapsed_ms / 1000);
    Ranking_Add(g_level.player_name, g_swallow.stars, g_level.level_time - time_used, g_swallow.life, g_level.level);

    napms(2000);
    clear();
    Ranking_Display(10);
    mvprintw(20, 10, "Press any key to exit...");
    refresh();
    nodelay(stdscr, FALSE);
    getch();
    napms(2000);
}

void Game_Shutdown() {
    Render_Shutdown();
}