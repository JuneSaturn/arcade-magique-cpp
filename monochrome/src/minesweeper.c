/*
---------------------------------------------------------------------------------------------
  
    MM   MM  III  NN   N  EEEEEE   SSSSS  W     W  EEEEEE  EEEEEE  PPPPP   EEEEEE  RRRRR 
    MM   MM   I   N N  N  E       S       W  W  W  E       E       P    P  E       R    R
    M M M M   I   N  N N  EEEEE    SSSS   W W W W  EEEEE   EEEEE   PPPPP   EEEEE   RRRRR
    M  M  M   I   N   NN  E            S  WW   WW  E       E       P       E       R    R
    M     M  III  N    N  EEEEEE  SSSSS   W     W  EEEEEE  EEEEEE  P       EEEEEE  R    R 
  
    MINESWEEPER from MAGIC ARCADE: MONOCHROME CONSOLE EDITION
    Prototype Version
    
    Modified on July 11, 2026
    June-Sugg Ko

---------------------------------------------------------------------------------------------
*/

// Include the required libraries
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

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

#define EMPTY    0
#define MARKED   1
#define MINE     2

int table[1028][1028];
int table_occupied[1028][1028];
int table_width;
int table_height;
int mines;

int cursor[2];

// Print the game table
void print_table() {
    for(int i=0; i<table_width; i++) {
        for(int j=0; j<table_height; j++) {
            if (table[i][j] == EMPTY) {
                printf("%s%d%s.", ANSI_COLOR_GRAY, table[i][j], ANSI_RESET);
            }
            else if (table[i][j] == MARKED) {
                printf("%s%s%d%s.", ANSI_BOLD, ANSI_COLOR_BG_BLUE, table[i][j], ANSI_RESET);
            }
            else if (table[i][j] == MINE) {
                printf("%s%s%s%s%s.", ANSI_BOLD, ANSI_COLOR_BG_RED, ANSI_COLOR_BLACK, "*", ANSI_RESET);
            }
        }
        printf("\n");
    }
}

// Locate the positions of mines
void lay_mines(int mines) {
    int remains = mines;
    while(1) {
        int x = rand() % table_width;
        int y = rand() % table_height;

        if (table[y][x] == EMPTY) {
            table[y][x] = MINE;
            remains--;
            
            if (remains <= 0) break;
        }
    }
}




/*-------------------------------------------------------------------------------------------------------

    0.
    ENTRY POINT

-------------------------------------------------------------------------------------------------------*/
int main() {
    unsigned int seed = (unsigned int)time(NULL);
    srand(seed);

    table_width = 12;
    table_height = 8;
    mines = 10;
    lay_mines(mines);

    int flag = 0;
    while(1) {
        // Clear the screen
        printf("\033[2J\033[H");

        print_table();
        printf("\n\n------------------------------\n\n");

        break;
    }

    // End the program
    return 0;
}