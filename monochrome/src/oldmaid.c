/*-------------------------------------------------------------------------------------------------------

     OOOO   L       DDDDD     MM   MM    AA    III  DDDDD
    O    O  L       D    D    M M M M   A  A    I   D    D
    O    O  L       D    D    M  M  M  AAAAAA   I   D    D
    O    O  L       D    D    M     M  A    A   I   D    D
     OOOO   LLLLLL  DDDDD     M     M  A    A  III  DDDDD
  
    OLD MAID from MAGIC ARCADE: MONOCHROME CONSOLE EDITION
    Prototype Version
    
    Modified on June 24, 2026
    by June Sugg

-------------------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    A = 1, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, J, Q, K, JOKER
} Rank;

typedef enum {
    SPADE, HEART, DIAMOND, CLUB, JOKER_BLACK, JOKER_RED
} Suit;

typedef struct {
    Suit suit;
    Rank rank;
} Card;

int main() {

    srand((unsigned int) time(NULL));

    Card deck[54];
    int idx = 0;
    for (int s=SPADE; s <= CLUB; s++) {
        for (int r=A; r <= 2; r++) {
        deck[idx].suit = (Suit)s;
        deck[idx].rank = (Rank)r;
        idx++;
        }
    }

    deck[idx++] = (Card){JOKER_BLACK, JOKER};
    deck[idx++] = (Card){JOKER_RED, JOKER};

    return 0;

}