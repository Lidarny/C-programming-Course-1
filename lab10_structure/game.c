#include "game.h"
#include "utf8.h"

#include <string.h>

const char RU_ALPHABET[] = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

static int find_keyboard_index(const char *pair) {
    for (int i = 0; i < RU_ALPHABET_LEN; i++)
        if (strncmp(RU_ALPHABET + i*2, pair, 2) == 0) return i;
    return -1;
}

void game_init(Game *g, const char *secret) {
    memset(g, 0, sizeof *g);
    for (int i = 0; i < WORD_LEN; i++) {
        g->secret[2*i]     = secret[2*i];
        g->secret[2*i + 1] = secret[2*i + 1];
        utf8_to_upper_cyrillic(&g->secret[2*i]);
    }
    g->secret[WORD_LEN * 2] = '\0';
    /* keyboard уже занулён memset → все COLOR_NONE */
}

int game_is_valid_guess(const char *guess) {
    return guess && utf8_is_cyrillic_word(guess, WORD_LEN);
}

void game_submit(Game *g, const char *guess) {
    Attempt *a = &g->attempts[g->attempt_count];

    for (int i = 0; i < WORD_LEN; i++) {
        a->letters[i].bytes[0] = guess[2*i];
        a->letters[i].bytes[1] = guess[2*i + 1];
        a->letters[i].bytes[2] = '\0';
        utf8_to_upper_cyrillic(a->letters[i].bytes);
        a->letters[i].color    = COLOR_GRAY;
    }
    a->valid = 1;

    /* Проход 1: точные совпадения (зелёные) */
    int used[WORD_LEN] = {0};
    for (int i = 0; i < WORD_LEN; i++) {
        if (strncmp(a->letters[i].bytes, g->secret + 2*i, 2) == 0) {
            a->letters[i].color = COLOR_GREEN;
            used[i] = 1;
        }
    }
    /* Проход 2: буква есть, но не на месте (жёлтые) */
    for (int i = 0; i < WORD_LEN; i++) {
        if (a->letters[i].color == COLOR_GREEN) continue;
        for (int j = 0; j < WORD_LEN; j++) {
            if (!used[j] && strncmp(a->letters[i].bytes, g->secret + 2*j, 2) == 0) {
                a->letters[i].color = COLOR_YELLOW;
                used[j] = 1;
                break;
            }
        }
    }

    g->attempt_count++;

    /* Обновление клавиатуры: цвет не понижается */
    for (int i = 0; i < WORD_LEN; i++) {
        int idx = find_keyboard_index(a->letters[i].bytes);
        if (idx >= 0 && a->letters[i].color > g->keyboard[idx])
            g->keyboard[idx] = a->letters[i].color;
    }

    int all_green = 1;
    for (int i = 0; i < WORD_LEN; i++)
        if (a->letters[i].color != COLOR_GREEN) { all_green = 0; break; }

    if (all_green)                              { g->won = 1; g->over = 1; }
    else if (g->attempt_count >= MAX_ATTEMPTS)  { g->over = 1; }
}