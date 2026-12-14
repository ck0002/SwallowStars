#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H
#define _CRT_SECURE_NO_WARNINGS
#define MAX_HUNTERS 10

typedef struct {
    // PODSTAWOWE
    int width;
    int height;
    int star_quota;
    int level_time;

    int swallow_start_life;
    int swallow_speed_min;
    int swallow_speed_max;
    

    int stars_speed;  // maksymalna predkosc giwazd
    int hunter_speed;
    int hunter_count;
    int hunter_spawn_interval;
    int hunter_type[2];
    int hunter_escalate; // już jest - włącza eskalację (0/1)
    int hunter_escalate_interval;     // DODAJ: co ile sekund (np. 20)
    int hunter_escalate_bounces;      // DODAJ: o ile zwiększyć bounces
	int hunter_escalate_count;     // DODAJ: co ile eskalacji (np. co 2)

    // DODATKOWE / ADVANCED
    int friendly_albatross;       // 0 do ilosci użyć
    int boss_eagle;               // 0/1
    int wind_gust_intensity;      // np. 0–3
	int night_fog;                // 0 do n (ilość jednostek mgły)
    int ascii_animation;          // 0/1

    int score_weight[4];          // stars, time, life, escalation

	char ranking_file[256];  // do jakiego pliku zapisywać rankingi

    int level;
    char player_name[32];
	float ratio; // stosunek terminala (do skalowania)
    int hunter_damage;  
    int boss_damage;

    int color_hunter_type[5];
    int color_star;        // COLOR_YELLOW = 3
    int color_albatross;   // COLOR_CYAN = 6
    int color_boss;        // COLOR_MAGENTA = 5
    int color_swallow;     // COLOR_GREEN = 2
} LevelConfig;

// globalny obiekt poziomu
extern LevelConfig g_level;

// funkcja do wczytywania poziomu
int LevelLoader_Load(const char* filename);

#endif