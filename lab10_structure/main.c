#include "game.h"
#include "ui.h"
#include "wordlist.h"

#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEFAULT_FILE "words.txt"

static void trim(char *s) {
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n-1])) s[--n] = '\0';
    size_t start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start) memmove(s, s + start, strlen(s + start) + 1);
}

int main(int argc, char **argv) {
    setlocale(LC_ALL, "");

    const char *path = argc > 1 ? argv[1] : DEFAULT_FILE;
    srand((unsigned)time(NULL));

    WordList list;
    char     err[512];
    if (wordlist_load(path, &list, err, sizeof err) != 0) {
        fprintf(stderr, "Ошибка загрузки словаря: %s\n", err);
        return 1;
    }

    Game game;
    game_init(&game, wordlist_random(&list));

    char line[128];
    char message[512] = "";

    while (!game.over) {
        ui_clear();
        ui_render(&game, message);
        message[0] = '\0';

        if (!fgets(line, sizeof line, stdin)) {
            printf("\nВвод закрыт.\n");
            break;
        }

        int has_nl = strchr(line, '\n') != NULL;
        trim(line);
        if (!has_nl) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }

        if (strcmp(line, "q") == 0 || strcmp(line, "Q") == 0) {
            printf("Выход.\n");
            wordlist_free(&list);
            return 0;
        }

        if (!game_is_valid_guess(line)) {
            snprintf(message, sizeof message,
                     "Ошибка ввода: нужно ровно %d кириллических букв "
                     "(без цифр, символов, пробелов).",
                     WORD_LEN);
            continue;
        }

        game_submit(&game, line);
    }

    ui_clear();
    ui_render(&game, "");
    if (game.won)
        printf("\nПоздравляем! Слово угадано: %s\n", game.secret);
    else if (game.over)
        printf("\nПопытки кончились. Загаданное слово: %s\n", game.secret);

    wordlist_free(&list);
    return 0;
}