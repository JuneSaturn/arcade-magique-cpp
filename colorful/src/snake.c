/*
---------------------------------------------------------------------------------------------
  
     SSSSS  NN   N    AA    K    K  EEEEEE
    S       N N  N   A  A   K   K   E
     SSSS   N  N N  AAAAAA  KKKK    EEEEE
         S  N   NN  A    A  K   K   E
    SSSSS   N    N  A    A  K    K  EEEEEE
  
    아케이드 매직: 컬러풀 콘솔 에디션 수록작 <스네이크>
    버전 1.00 (알파)
  
    2026년 11월 6일 수정
    준석

---------------------------------------------------------------------------------------------
*/

// 보안 경고 방지
#define _CRT_SECURE_NO_WARNINGS

// Include some necessary libraries.
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

// Windows only
#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// ANSI Macros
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

// Custom Macros
#define DIR_UP           90
#define DIR_LEFT         180
#define DIR_DOWN         270
#define DIR_RIGHT        0
#define DIR_UPPER_LEFT   135
#define DIR_UPPER_RIGHT  45
#define DIR_BOTTOM_LEFT  225
#define DIR_BOTTOM_RIGHT 315
#define OBSTACLE_MAX_QTY 20

// 게임 보드 크기 상한과 버퍼 크기
// 칸 하나는 ANSI 코드를 포함해 최대 15바이트(뱀 머리: 배경색 5 + 글자색 5 + 문자 1 + 리셋 4)라서 16으로 잡음.
// 원본의 2048바이트는 35x8 필드(약 2,800바이트)도 담지 못해 매 프레임 버퍼를 넘쳐 썼음.
#define GAMEBOARD_MIN_W      5
#define GAMEBOARD_MIN_H      5
#define GAMEBOARD_MAX_W      64
#define GAMEBOARD_MAX_H      32
#define CELL_MAX_BYTES   16
#define GAMEBOARD_BUF_SIZE   (GAMEBOARD_MAX_W * GAMEBOARD_MAX_H * CELL_MAX_BYTES + GAMEBOARD_MAX_H + 1)
#define SNAKE_MAX_LENGTH ((GAMEBOARD_MAX_W - 2) * (GAMEBOARD_MAX_H - 2))

// Other Macros
#define SEED_BY_TIME     1
#define SEED_CUSTOM      2

// 좌표 구조체
typedef struct Coordinates {
    int x;
    int y;
} Coordinates;

// 게임 구조체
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
    size_t gameboard_len; // 매번 strlen을 사용하는 일을 방지함
    
    Coordinates spawn_point;
    Coordinates latest_pos;

    const char *message;   // 다음 화면에 보여줄 안내 문구
} Game; 

// 세팅 구조체
typedef struct Setting {
    int  diff;
    int  mode;
    bool show_border;

    int  evil_snakes_qty;
    int  obstacles_max_qty;
    bool obstacles_altered;
} Setting;

// Move command table
typedef struct MoveCommand {
    const char *full;
    const char *abbr;
    int dx, dy, dir;
    const char *msg;
} MoveCommand;

static const MoveCommand MOVE_COMMANDS[] = {
    { "up",    "u",  0, -1, DIR_UP,    "MOVING UP..."           },
    { "down",  "d",  0,  1, DIR_DOWN,  "MOVING DOWN..."         },
    { "left",  "l", -1,  0, DIR_LEFT,  "MOVING TO THE LEFT..."  },
    { "right", "r",  1,  0, DIR_RIGHT, "MOVING TO THE RIGHT..." },
};

// Define CUI objects
const char* wall            = ANSI_COLOR_BG_WHITE " " ANSI_RESET;
const char* space           = ANSI_COLOR_GRAY     "." ANSI_RESET;
const char* snake_head      = ANSI_COLOR_BG_YELLOW  ANSI_COLOR_BLACK "O" ANSI_RESET;
const char* snake_body      = ANSI_COLOR_BG_YELLOW  ANSI_COLOR_BLACK "," ANSI_RESET;
const char* evil_snake_head = ANSI_COLOR_BG_MAGENTA ANSI_COLOR_BLACK "O" ANSI_RESET;
const char* evil_snake_body = ANSI_COLOR_BG_MAGENTA ANSI_COLOR_BLACK "," ANSI_RESET;
const char* food            = ANSI_COLOR_CYAN "8" ANSI_RESET;
const char* obstacle        = ANSI_COLOR_BLUE "^" ANSI_RESET;
const char* fainted         = ANSI_COLOR_RED  "x" ANSI_RESET;

// Variables
unsigned int seed;
// TODO: Add something



/*
---------------------------------------------------------------------------------------------

    1.
    SYSTEM FUNCTIONS

---------------------------------------------------------------------------------------------
*/
/*-------------------------------------------------------------------------------------------
    1-1. Uncategorized
-------------------------------------------------------------------------------------------*/
// Clear the screen
void clear_screen() {
    printf("\033[2J\033[H");
}
/* --- End of 1-1 --- */


/*-------------------------------------------------------------------------------------------
    1-2. Windows Only
-------------------------------------------------------------------------------------------*/
static void enable_ansi(void) {
#ifdef _WIN32
    // 구형 Windows 콘솔에서도 ANSI 이스케이프 실행 보장
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}
/* --- End of 1-2 --- */




/*
---------------------------------------------------------------------------------------------
    보조 함수
---------------------------------------------------------------------------------------------
*/
static bool same_pos(Coordinates a, Coordinates b) {
    return a.x == b.x && a.y == b.y;
}

// 좌표칸이 뱀이나 장애물(앞에서부터 obstacle_count개)로 차 있는지
static bool is_occupied(const Game *g, int obstacle_count, int x, int y) {
    for (int i = 0; i < g->snake_length; i++) {
        if (g->snake_pos[i].x == x && g->snake_pos[i].y == y) return true;
    }
    for (int i = 0; i < obstacle_count; i++) {
        if (g->obstacles_pos[i].x == x && g->obstacles_pos[i].y == y) return true;
    }
    return false;
}

// 벽 안쪽 빈 칸 중 하나를 균등한 확률로 골라 out에 넣으며 빈 칸이 없으면 false 출력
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

// 게임판(gameboard)에 버퍼에 문자열 덧붙이기
static void gameboard_append(Game *g, const char *str) {
    size_t n = strlen(str);
    if (g->gameboard_len + n >= sizeof(g->gameboard)) return;
    memcpy(g->gameboard + g->gameboard_len, str, n + 1);
    g->gameboard_len += n;
}

// 좌표에 그릴 모양 하나 고르기 (우선순위: 머리 > 몸 > 장애물 > 먹이 > 벽 > 빈칸)
// 칸마다 정확히 하나만 반환하므로, 무엇이 겹쳐 있어도 한 줄의 칸 수는 항상 필드 너비와 같음.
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




/*
---------------------------------------------------------------------------------------------

    2.
    GAME CONTROL FUNCTIONS

---------------------------------------------------------------------------------------------
*/
// Initiate the game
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

void show_gameboard(const Game *g) {
    fputs(g -> gameboard, stdout);
}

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

        // Update food position, avoiding the snake and obstacles
        if (!pick_empty_cell(g, s->obstacles_max_qty, false, &g->food_pos)) {
            g->finished   = true;
            g->food_pos.x = 0;
            g->food_pos.y = 0;
        }
    }

    make_gameboard(g, s);
}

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

// 게이머의 명령을 받고 처리하는 함수
void commander(Game *g, int *flag) {
    if (g->message[0] != '\0') printf("%s\n", g->message);
    printf("YOUR POSITION IS... (%d, %d)\n",    g -> snake_pos[0].x, g -> snake_pos[0].y);
    printf("YOUR LATEST POSITION: (%d, %d)\n",  g -> latest_pos.x,   g -> latest_pos.y);
    printf("LENGTH: %d\n",                      g -> snake_length);
    printf("FOOD: (%d, %d)\n",                  g -> food_pos.x,     g -> food_pos.y);
    printf("DIR: %d / MOVES: %d\n",             g -> snake_dir,      g -> moves);
    
    char cmd[50];
    printf("WHERE TO GO?: ");
    fflush(stdout);

    // 길이 제한(%49s)으로 버퍼 넘침 방지, 입력이 끝나면(EOF) 무한 루프 대신 종료
    if (scanf("%49s", cmd) != 1) {
        *flag = 1;
        return;
    }
    
    for (int i = 0; cmd[i] != '\0'; i++) {
        cmd[i] = (char)tolower((unsigned char)cmd[i]);
    }

    for (size_t i = 0; i < sizeof(MOVE_COMMANDS) / sizeof(MOVE_COMMANDS[0]); i++) {
        const MoveCommand *c = &MOVE_COMMANDS[i];
        if (strcmp(cmd, c->full) == 0 || strcmp(cmd, c->abbr) == 0) {
            if (move_snake(g, c->dx, c->dy)) {
                g->snake_dir = c->dir;
                g->message   = c->msg;
            } else {
                g->message = "!! YOU CAN'T TURN BACK !!";
            }
            return;
        }
    }

    if (strcmp(cmd, "back") == 0 || strcmp(cmd, "exit") == 0 || strcmp(cmd, "quit") == 0) {
        *flag = 1;
        return;
    }

    g -> message = "!! AN UNKNOWN COMMAND. TRY AGAIN !!";
}

// Set the seed
void set_seed(int mode) {
    switch(mode) {
        case SEED_CUSTOM:
            printf("시드를 입력하십시오: ");
            if (scanf("%u", &seed) != 1) {
                // Discard the rest of the line
                int c;
                while ((c = getchar()) != '\n' && c != EOF) { } 

                printf("입력이 유효하지 않았기 때문에 자동으로 시드가 설정되었습니다.\n");
                seed = (unsigned int)time(NULL);
            }
        break;
        case SEED_BY_TIME:
            seed = (unsigned int)time(NULL);
        break;
    }
}




/*
---------------------------------------------------------------------------------------------

    3.
    SCENE CONTROL FUNCTIONS

---------------------------------------------------------------------------------------------
*/

void show_title() {
    clear_screen();
    printf("\n\n\n\n\n\n");
    printf(
        "     SSSSS  NN   N    AA    K    K  EEEEEE\n"
        "    S       N N  N   A  A   K   K   E\n"
        "     SSSS   N  N N  AAAAAA  KKKK    EEEEE\n"
        "         S  N   NN  A    A  K   K   E\n"
        "    SSSSS   N    N  A    A  K    K  EEEEEE\n"
    );
    printf("\n-Magic Arcade");
    printf("\n\n\nCreated by June Saturn");
    printf("\n\n\n\n\n\n\n\n\n\nType anything and press [Enter] to start: ");
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
}




/*
---------------------------------------------------------------------------------------------

    0.
    ENTRY POINT

---------------------------------------------------------------------------------------------
*/
#ifndef SNAKE_NO_MAIN
int main() {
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

    // End the program
    return 0;
}
#endif