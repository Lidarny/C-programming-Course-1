#include "ui.h"
#include "config.h"

#include <stdio.h>
#include <string.h>

static const char *color_code(LetterColor c) {
    switch (c) {
        case COLOR_GREEN:  return "\x1b[102m\x1b[30m";
        case COLOR_YELLOW: return "\x1b[103m\x1b[30m";
        case COLOR_GRAY:   return "\x1b[100m\x1b[97m";
        default:           return "";
    }
}

void ui_clear(void) {
    printf("\x1b[2J\x1b[H");
}

static void ui_draw_board(const Game *g) {
    for (int r = 0; r < MAX_ATTEMPTS; r++) {
        printf("  ");
        if (r >= g->attempt_count) {
            for (int i = 0; i < WORD_LEN; i++) printf("[ ] ");
        } else {
            const Attempt *a = &g->attempts[r];
            for (int i = 0; i < WORD_LEN; i++)
                printf("%s %.2s \x1b[0m",
                       color_code(a->letters[i].color),
                       a->letters[i].bytes);
        }
        printf("\n");
    }
}

static void ui_draw_keyboard(const Game *g) {
    static const int   row_lens[3]    = { 12, 11, 10 };
    static const char *keyboard_rows[3] = {
        "йцукенгшщзхъ",
        "фывапролджэ",
        "ячсмитьбюё"
    };

    for (int r = 0; r < 3; r++) {
        printf("  ");
        const char *row = keyboard_rows[r];
        for (int k = 0; k < row_lens[r]; k++) {
            const char *pair = row + k*2;
            int idx = -1;
            for (int i = 0; i < RU_ALPHABET_LEN; i++) {
                if (strncmp(RU_ALPHABET + i*2, pair, 2) == 0) { idx = i; break; }
            }
            LetterColor c = (idx >= 0) ? g->keyboard[idx] : COLOR_NONE;
            if (c == COLOR_NONE) printf(" %.2s ", pair);
            else                 printf("%s %.2s \x1b[0m", color_code(c), pair);
        }
        printf("\n");
    }
}

void ui_render(const Game *g, const char *message) {
    ui_draw_board(g);
    printf("\n");
    ui_draw_keyboard(g);
    printf("\nПопытка %d из %d. Введите слово (%d кириллических букв) или 'q' для выхода.\n",
           g->attempt_count + 1 <= MAX_ATTEMPTS ? g->attempt_count + 1 : MAX_ATTEMPTS,
           MAX_ATTEMPTS, WORD_LEN);
    if (message && message[0]) printf("\n%s\n", message);
}