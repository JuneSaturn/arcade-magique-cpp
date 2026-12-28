/*-------------------------------------------------------------------------------------------------------
  
     SSSSS  NN   N    AA    K    K  EEEEEE
    S       N N  N   A  A   K   K   E
     SSSS   N  N N  AAAAAA  KKKK    EEEEE
         S  N   NN  A    A  K   K   E
    SSSSS   N    N  A    A  K    K  EEEEEE
  
    SNAKE from MAGIC ARCADE: COLORFUL CONSOLE EDITION
    Version 0.1.3
    
    Modified on December 28, 2026
    by June Sugg

-------------------------------------------------------------------------------------------------------*/

// Suppress MSVC security warnings
#define _CRT_SECURE_NO_WARNINGS

// Make usleep() available on Linux with -std=c11
#define _DEFAULT_SOURCE

// Include the required headers
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
#include "../../locales/locale.h"

// Platform-specific headers (Windows / macOS, Linux)
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <termios.h>
#include <unistd.h>
#endif


/*-------------------------------------------------------------------------------------------
    Macros
-------------------------------------------------------------------------------------------*/
// ANSI escape codes
#define ANSI_RESET                 "\033[0m"
#define ANSI_BOLD                  "\033[01m"
#define ANSI_ITALIC                "\033[3m"
#define ANSI_UNDERLINE             "\033[4m"
#define ANSI_INVERT                "\033[7m"
#define ANSI_STRIKEOUT             "\033[9m"
#define ANSI_COLOR_BLACK           "\033[30m"
#define ANSI_COLOR_RED             "\033[31m"
#define ANSI_COLOR_GREEN           "\033[32m"
#define ANSI_COLOR_YELLOW          "\033[33m"
#define ANSI_COLOR_BLUE            "\033[34m"
#define ANSI_COLOR_MAGENTA         "\033[35m"
#define ANSI_COLOR_CYAN            "\033[36m"
#define ANSI_COLOR_WHITE           "\033[37m"
#define ANSI_COLOR_RESET           "\033[39m"
#define ANSI_COLOR_GRAY            "\033[90m"
#define ANSI_COLOR_BG_BLACK        "\033[40m"
#define ANSI_COLOR_BG_RED          "\033[41m"
#define ANSI_COLOR_BG_GREEN        "\033[42m"
#define ANSI_COLOR_BG_YELLOW       "\033[43m"
#define ANSI_COLOR_BG_BLUE         "\033[44m"
#define ANSI_COLOR_BG_MAGENTA      "\033[45m"
#define ANSI_COLOR_BG_CYAN         "\033[46m"
#define ANSI_COLOR_BG_WHITE        "\033[47m"
#define ANSI_COLOR_BG_RESET        "\033[49m"
#define ANSI_COLOR_BG_ALL_BLACK    "\033[40m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_RED      "\033[41m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_GREEN    "\033[42m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_YELLOW   "\033[43m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_BLUE     "\033[44m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_MAGENTA  "\033[45m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_CYAN     "\033[46m\033[2J\033[1;1H"
#define ANSI_COLOR_BG_ALL_WHITE    "\033[47m\033[2J\033[1;1H"
#define ANSI_BOLD_REMOVE           "\033[22m"
#define ANSI_ITALIC_REMOVE         "\033[23m"
#define ANSI_UNDERLINE_REMOVE      "\033[24m"
#define ANSI_INVERT_REMOVE         "\033[27m"
#define ANSI_STRIKEOUT_REMOVE      "\033[29m"

// System
#define THIS_VERSION     "v0.1.3"

// Units
#define DIR_UP           90
#define DIR_LEFT         180
#define DIR_DOWN         270
#define DIR_RIGHT        0
#define DIR_UPPER_LEFT   135
#define DIR_UPPER_RIGHT  45
#define DIR_BOTTOM_LEFT  225
#define DIR_BOTTOM_RIGHT 315
#define OBSTACLE_MAX_QTY 20

// Gameboard
#define GAMEBOARD_MIN_W    5
#define GAMEBOARD_MIN_H    5
#define GAMEBOARD_MAX_W    64
#define GAMEBOARD_MAX_H    32
#define CELL_MAX_BYTES     16
#define GAMEBOARD_BUF_SIZE (GAMEBOARD_MAX_W * GAMEBOARD_MAX_H * CELL_MAX_BYTES + GAMEBOARD_MAX_H + 1)
#define SNAKE_MAX_LENGTH   ((GAMEBOARD_MAX_W - 2) * (GAMEBOARD_MAX_H - 2))

// Seed
#define SEED_BY_TIME 1
#define SEED_CUSTOM  2

typedef struct Coordinates {
    int x;
    int y;
} Coordinates;

typedef struct Game {
    int snake_length;
    int snake_dir;
    Coordinates snake_pos[SNAKE_MAX_LENGTH];
    
    int score_time;
    int moves;
    bool gameover;
    bool finished;
    Coordinates food_pos;
    Coordinates obstacles_pos[OBSTACLE_MAX_QTY];
    
    int gameboard_width;
    int gameboard_height;
    char gameboard[GAMEBOARD_BUF_SIZE];
    size_t gameboard_len;
    
    Coordinates spawn_point;
    Coordinates latest_pos;

    const char *message;
} Game; 

typedef struct Setting {
    int  diff;
    int  mode;
    bool show_border;

    int  evil_snakes_qty;
    int  obstacles_max_qty;
    bool obstacles_altered;
} Setting;

const char* wall            = ANSI_COLOR_BG_WHITE " " ANSI_RESET;
const char* space           = ANSI_COLOR_GRAY     "." ANSI_RESET;
const char* snake_head      = ANSI_COLOR_BG_YELLOW  ANSI_COLOR_BLACK "O" ANSI_RESET;
const char* snake_body      = ANSI_COLOR_BG_YELLOW  ANSI_COLOR_BLACK "," ANSI_RESET;
const char* evil_snake_head = ANSI_COLOR_BG_MAGENTA ANSI_COLOR_BLACK "O" ANSI_RESET;
const char* evil_snake_body = ANSI_COLOR_BG_MAGENTA ANSI_COLOR_BLACK "," ANSI_RESET;
const char* food            = ANSI_COLOR_CYAN "8" ANSI_RESET;
const char* obstacle        = ANSI_COLOR_BLUE "^" ANSI_RESET;
const char* fainted         = ANSI_COLOR_RED  "x" ANSI_RESET;

// Language
Locale locale = EN_US;

unsigned int seed;
// TODO: Add something




/*-------------------------------------------------------------------------------------------------------

    1.
    SYSTEM FUNCTIONS

-------------------------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------------------------
    1-1. Uncategorized
-------------------------------------------------------------------------------------------------------*/
// Clear the screen
void clear_screen() {
    printf("\033[2J\033[H");
}
/* --- End of 1-1 --- */


/*-------------------------------------------------------------------------------------------------------
    1-2. Windows Only
-------------------------------------------------------------------------------------------------------*/
static void enable_ansi(void) {
#ifdef _WIN32
    // Print UTF-8 text correctly
    SetConsoleOutputCP(CP_UTF8);

    // Make older Windows consoles interpret ANSI escape codes as well
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}
/* --- End of 1-2 --- */


/*-------------------------------------------------------------------------------------------------------
    1-3. Board Helpers
-------------------------------------------------------------------------------------------------------*/
static bool same_pos(Coordinates a, Coordinates b) {
    return a.x == b.x && a.y == b.y;
}
//-------------------------------------------------------------------------------------------------------

static bool is_occupied(const Game *g, int obstacle_count, int x, int y) {
    for (int i = 0; i < g->snake_length; i++) {
        if (g->snake_pos[i].x == x && g->snake_pos[i].y == y) return true;
    }
    for (int i = 0; i < obstacle_count; i++) {
        if (g->obstacles_pos[i].x == x && g->obstacles_pos[i].y == y) return true;
    }
    return false;
}
//-------------------------------------------------------------------------------------------------------

static bool pick_empty_cell(const Game *g, int obstacle_count, bool keep_spawn_clear, Coordinates *out) {
    int free_count = 0;
    int target = -1;

    for (int pass = 0; pass < 2; pass++) {
        int index = 0;
        for (int y = 2; y <= g->gameboard_height - 1; y++) {
            for (int x = 2; x <= g->gameboard_width - 1; x++) {
                if (is_occupied(g, obstacle_count, x, y)) continue;
                if (keep_spawn_clear &&
                    abs(x - g->spawn_point.x) + abs(y - g->spawn_point.y) <= 1) continue;

                if (pass == 0) {
                    free_count++;
                } else if (index++ == target) {
                    out->x = x;
                    out->y = y;
                    return true;
                }
            }
        }
        if (free_count == 0) return false;
        target = rand() % free_count;
    }
    return false;
}
//-------------------------------------------------------------------------------------------------------

static void gameboard_append(Game *g, const char *str) {
    size_t n = strlen(str);
    if (g->gameboard_len + n >= sizeof(g->gameboard)) return;
    memcpy(g->gameboard + g->gameboard_len, str, n + 1);
    g->gameboard_len += n;
}
//-------------------------------------------------------------------------------------------------------

static const char *cell_at(const Game *g, const Setting *s, int x, int y) {
    if (g->snake_pos[0].x == x && g->snake_pos[0].y == y) {
        return g->gameover ? fainted : snake_head;
    }
    for (int k = 1; k < g->snake_length; k++) {
        if (g->snake_pos[k].x == x && g->snake_pos[k].y == y) return snake_body;
    }
    for (int k = 0; k < s->obstacles_max_qty; k++) {
        if (g->obstacles_pos[k].x == x && g->obstacles_pos[k].y == y) return obstacle;
    }
    if (g->food_pos.x == x && g->food_pos.y == y) return food;
    if (y == 1 || y == g->gameboard_height || x == 1 || x == g->gameboard_width) return wall;
    return space;
}
/* --- End of 1-3 --- */


/*-------------------------------------------------------------------------------------------
    1-4. Key Input
-------------------------------------------------------------------------------------------*/
#ifdef _WIN32
void key_init() {
    fflush(stdout);
}
void key_end() {}
int key_get() {
    int c;
    if (!_kbhit()) return 0;
    c = _getch();
    if (c == 0 || c == 224) {
        switch (_getch()) { case 72: return 'U'; case 80: return 'D';
                            case 75: return 'L'; case 77: return 'R'; }
        return 0;
    }
    return c;
}
#else
static struct termios orig;

void key_init() {
    // Show any buffered text before waiting for input
    fflush(stdout);
    
    struct termios t;
    tcgetattr(0, &orig); t = orig;

    // Turn off ICANON and ECHO; keep ISIG on so Ctrl+C still works
    t.c_lflag &= ~(ICANON | ECHO);

    // Non-blocking: read() returns immediately even if no key is pressed
    t.c_cc[VMIN] = 0; t.c_cc[VTIME] = 0;

    // Apply the new settings
    tcsetattr(0, TCSANOW, &t);
}

void key_end() { 
    tcsetattr(0, TCSANOW, &orig);
}

int key_get() {
    unsigned char c, s[2];
    if (read(0, &c, 1) != 1) return 0;
    if (c == 27 && read(0, s, 2) == 2 && s[0] == '[') {
        switch (s[1]) { case 'A': return 'U'; case 'B': return 'D';
                        case 'D': return 'L'; case 'C': return 'R'; }
        return 0;
    }
    return c;
}
#endif
/* --- End of 1-4 --- */


/*-------------------------------------------------------------------------------------------------------

    2.
    GAME CONTROL FUNCTIONS

-------------------------------------------------------------------------------------------------------*/
void init_game(Game *g, Setting *s, int fw, int fh) {
    // Zero out game and state structs to prevent garbage values
    memset(g, 0, sizeof *g);
    memset(s, 0, sizeof *s);

    if (fw < GAMEBOARD_MIN_W) fw = GAMEBOARD_MIN_W;
    if (fw > GAMEBOARD_MAX_W) fw = GAMEBOARD_MAX_W;
    if (fh < GAMEBOARD_MIN_H) fh = GAMEBOARD_MIN_H;
    if (fh > GAMEBOARD_MAX_H) fh = GAMEBOARD_MAX_H;

    g -> snake_length = 1;
    g -> gameover = false;
    
    g -> gameboard_width  = fw;
    g -> gameboard_height = fh;
    
    g -> spawn_point.x  = rand() % (fw - 2) + 2;
    g -> spawn_point.y  = rand() % (fh - 2) + 2;
    g -> snake_pos[0]   = g -> spawn_point;
    g -> latest_pos     = g -> spawn_point;

    s -> show_border       = true;
    s -> obstacles_max_qty = 5;
    s -> obstacles_altered = false;
    if (s->obstacles_max_qty > OBSTACLE_MAX_QTY) s->obstacles_max_qty = OBSTACLE_MAX_QTY;

    for(int i = 0; i < (s -> obstacles_max_qty); i++) {
        if (!pick_empty_cell(g, i, true, &(g -> obstacles_pos[i]))) {
            s->obstacles_max_qty = i;
            break;
        }
    }

    pick_empty_cell(g, s->obstacles_max_qty, false, &g->food_pos);

    g->gameboard[0]  = '\0';
    g->gameboard_len = 0;
    g->message   = "";
}
//-------------------------------------------------------------------------------------------------------

void make_gameboard(Game *g, const Setting *s) {
    g->gameboard[0]  = '\0';
    g->gameboard_len = 0;

    for (int y = 1; y <= g->gameboard_height; y++) {
        for (int x = 1; x <= g->gameboard_width; x++) {
            gameboard_append(g, cell_at(g, s, x, y));
        }
        gameboard_append(g, "\n");
    }
}
//-------------------------------------------------------------------------------------------------------

void show_gameboard(const Game *g) {
    fputs(g -> gameboard, stdout);
}
//-------------------------------------------------------------------------------------------------------

void update_gameboard(Game *g, Setting *s) {
    Coordinates head = g->snake_pos[0];

    if (head.x <= 1 || head.x >= g->gameboard_width || head.y <= 1 || head.y >= g->gameboard_height) {
        g->gameover = true;
    }

    for (int i = 1; i < g->snake_length; i++) {
        if (same_pos(head, g->snake_pos[i])) g->gameover = true;
    }

    for (int i = 0; i < s->obstacles_max_qty; i++) {
        if (same_pos(head, g->obstacles_pos[i])) g->gameover = true;
    }

    if (!g->gameover && same_pos(head, g->food_pos)) {
        if (g->snake_length < SNAKE_MAX_LENGTH) {
            g->snake_pos[g->snake_length] = g->snake_pos[g->snake_length - 1];
            g->snake_length += 1;
        }

        // TODO: Update positions of the obstacles

        if (!pick_empty_cell(g, s->obstacles_max_qty, false, &g->food_pos)) {
            g->finished   = true;
            g->food_pos.x = 0;
            g->food_pos.y = 0;
        }
    }

    make_gameboard(g, s);
}
//-------------------------------------------------------------------------------------------------------

static bool move_snake(Game *g, int dx, int dy) {
    Coordinates next;
    next.x = g->snake_pos[0].x + dx;
    next.y = g->snake_pos[0].y + dy;

    if (g->snake_length >= 2 && same_pos(next, g->snake_pos[1])) return false;

    g->latest_pos = g->snake_pos[0];
    for (int i = g->snake_length - 1; i >= 1; i--) {
        g->snake_pos[i] = g->snake_pos[i - 1];
    }
    g->snake_pos[0] = next;
    g->moves += 1;

    return true;
}
//-------------------------------------------------------------------------------------------------------

void commander(Game *g, int *flag) {
    if (g->message[0] != '\0') printf("%s\n",   g->message);
    printf("YOUR POSITION: (%d, %d)\n",         g -> snake_pos[0].x, g -> snake_pos[0].y);
    printf("YOUR LATEST POSITION: (%d, %d)\n",  g -> latest_pos.x,   g -> latest_pos.y);
    printf("LENGTH: %d\n",                      g -> snake_length);
    printf("FOOD POSITION: (%d, %d)\n",         g -> food_pos.x,     g -> food_pos.y);
    printf("DIR: %d / MOVES: %d\n",             g -> snake_dir,      g -> moves);
    printf("________________________________________________\n");
    printf("   [W]   \n");
    printf("[A][S][D]\n");
    printf("             < MAKE SURE [CAPS LOCK] IS OFF >\n");
    printf("   [Z]   \n");
    printf("[Q][S][D]\n");
    printf(" TO MOVE");

    int key;
    key_init();
    while ((key = key_get()) == 0) {
    #ifdef _WIN32
        Sleep(10);
    #else
        usleep(10000);
    #endif
    }
    key_end();

    int next = DIR_UP;
    int dx = 0;
    int dy = 0;

    switch(key) {
        case 'w': case 'z':
            next = DIR_UP;
            dy = -1;
        break;
        case 'a': case 'q':
            next = DIR_LEFT;
            dx = -1;
        break;
        case 's':
            next = DIR_DOWN;
            dy = 1;
        break;
        case 'd':
            next = DIR_RIGHT;
            dx = 1;
        break;
        /*
        case 'q':
            *flag = 1;
            return;
        break;
        */
        default:
        return;
    }

    if (move_snake(g, dx, dy)) {
        g->snake_dir = next;
        g->message = "";
    }
    else {
        g->message = "!! YOU CAN'T TURN BACK !!";
    }
    
    dx = 0;
    dy = 0;
        
}
//-------------------------------------------------------------------------------------------------------

void set_seed(int mode) {
    switch(mode) {
        case SEED_CUSTOM:
            printf("%s\n: ", locale_get(locale, LAM_SEEDCUSTOM));
            if (scanf("%u", &seed) != 1) {
                // Discard the rest of the line
                int c;
                while ((c = getchar()) != '\n' && c != EOF) { } 

                printf("%s\n", locale_get(locale, LAM_SEEDINVALID));
                seed = (unsigned int)time(NULL);
            }
        break;
        case SEED_BY_TIME:
            seed = (unsigned int)time(NULL);
        break;
    }
}




/*-------------------------------------------------------------------------------------------------------

    3.
    SCENE CONTROL FUNCTIONS

-------------------------------------------------------------------------------------------------------*/

void show_title() {
    clear_screen();
    printf("\n\n\n\n\n\n");
    printf("%s%s", ANSI_BOLD, ANSI_COLOR_YELLOW);
    printf(
        "     SSSSS  NN   N    AA    K    K  EEEEEE\n"
        "    S       N N  N   A  A   K   K   E     \n"
        "     SSSS   N  N N  AAAAAA  KKKK    EEEEE \n"
        "         S  N   NN  A    A  K   K   E     \n"
        "    SSSSS   N    N  A    A  K    K  EEEEEE\n"
    );
    printf("\n    %s", THIS_VERSION);
    printf("%s", ANSI_RESET);
    printf("\n\n\n\n    %s", locale_get(locale, LAM_TITLE));
    printf("\n\n    Created by June Saturn");
    printf("\n\n\n\n\n\n\n\n\n\n%s", locale_get(locale, LAM_TOSTART));
    
    key_init();
    while(1) {
        int key = key_get();
        if (key == ' ' || key == '\r' || key == '\n') {
            break;
        }
        #ifdef _WIN32
            Sleep(10);
        #else
            usleep(10000);
        #endif
    }
    key_end();
}

void show_gameend(Game *g) {

    printf("\n\nPRESS [SPACE] OR [ENTER] TO QUIT");

    key_init();
    while(1) {
        int key = key_get();
        if (key == ' ' || key == '\r' || key == '\n') {
            break;
        }
        #ifdef _WIN32
            Sleep(10);
        #else
            usleep(10000);
        #endif
    }
    key_end();

}




/*-------------------------------------------------------------------------------------------------------

    0.
    ENTRY POINT

-------------------------------------------------------------------------------------------------------*/
#ifndef SNAKE_NO_MAIN
int main() {
    // Draw each frame at once
    setvbuf(stdout, NULL, _IOFBF, 65536);

    // Enable UTF-8 output and ANSI escape codes on Windows
    enable_ansi();

    // Set the seed for random number generation
    set_seed(SEED_BY_TIME);

    // Seed the random number generator
    srand(seed);
    
    // Title screen
    show_title();

    // Define game and setting structs, then initialize
    Game game;
    Setting setting;
    init_game(&game, &setting, 35, 8);
    
    int flag = 0;
    while(1) {
        // Clear the screen
        clear_screen();
        
        // Refresh the game board after handling collisions & food
        update_gameboard(&game, &setting);
        show_gameboard(&game);
        
        // If game over
        if (game.gameover) {
            printf("\nGAME OVER");
            break;
        }
        if (game.finished) {
            printf("\nFINISHED\nTHE END");
            break;
        }
        
        // Wait for the command
        commander(&game, &flag);
        if (flag == 1) break;
    }

    show_gameend(&game);

    // End the program
    return 0;
}
#endif