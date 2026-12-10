#ifndef GAME_H
#define GAME_H

#include "config.h"

typedef enum {
    COLOR_NONE   = 0,
    COLOR_GRAY   = 1,   /* буквы нет в слове               */
    COLOR_YELLOW = 2,   /* буква есть, но не на этом месте */
    COLOR_GREEN  = 3    /* буква на своём месте            */
} LetterColor;

typedef struct {
    char        bytes[3];   /* 2 байта UTF-8 + '\0' */
    LetterColor color;
} Letter;

typedef struct {
    Letter letters[WORD_LEN];
    int    valid;
} Attempt;

typedef struct {
    char        secret[WORD_LEN * 2 + 1];   /* 5 букв × 2 байта + '\0' */
    Attempt     attempts[MAX_ATTEMPTS];
    int         attempt_count;
    int         won;
    int         over;
    LetterColor keyboard[RU_ALPHABET_LEN];
} Game;

void game_init(Game *g, const char *secret);
int  game_is_valid_guess(const char *guess);
void game_submit(Game *g, const char *guess);

#endif