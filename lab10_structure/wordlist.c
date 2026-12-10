#include "wordlist.h"
#include "config.h"
#include "utf8.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = '\0';
}

int wordlist_load(const char *filename, WordList *out, char *err, size_t err_size) {
    out->words = NULL;
    out->count = 0;

    FILE *f = fopen(filename, "r");
    if (!f) {
        snprintf(err, err_size, "не удалось открыть файл '%s'", filename);
        return -1;
    }

    size_t cap = 0;
    char   line[256];
    int    line_no = 0;
    int    result = 0;

    while (fgets(line, sizeof line, f)) {
        line_no++;

        /* строка не влезла целиком — дочитываем остаток, чтобы не «поехали»
           номера строк и содержимое следующих */
        if (strchr(line, '\n') == NULL && !feof(f)) {
            int c;
            while ((c = fgetc(f)) != '\n' && c != EOF) { }
        }
        trim_newline(line);

        if (line[0] == '\0' || line[0] == '#') continue;

        if (!utf8_is_cyrillic_word(line, WORD_LEN)) {
            snprintf(err, err_size,
                     "строка %d: '%s' — не %d кириллических букв "
                     "(допустимы только буквы русского алфавита, без цифр и символов)",
                     line_no, line, WORD_LEN);
            result = -1;
            break;
        }

        /* приведение к верхнему регистру на месте */
        for (size_t i = 0; line[i]; i += 2)
            utf8_to_upper_cyrillic(&line[i]);

        if (out->count == cap) {
            size_t ncap = cap ? cap * 2 : 16;
            char **nw = realloc(out->words, ncap * sizeof *nw);
            if (!nw) { snprintf(err, err_size, "не хватило памяти"); result = -1; break; }
            out->words = nw;
            cap = ncap;
        }

        char *copy = malloc(strlen(line) + 1);
        if (!copy) { snprintf(err, err_size, "не хватило памяти"); result = -1; break; }
        strcpy(copy, line);
        out->words[out->count++] = copy;
    }

    if (ferror(f)) { snprintf(err, err_size, "ошибка чтения файла"); result = -1; }
    fclose(f);

    if (result == 0 && out->count == 0) {
        snprintf(err, err_size,
                 "файл '%s' пуст (нет валидных слов длины %d)",
                 filename, WORD_LEN);
        result = -1;
    }

    if (result != 0) wordlist_free(out);
    return result;
}

void wordlist_free(WordList *list) {
    if (!list) return;
    for (size_t i = 0; i < list->count; i++) free(list->words[i]);
    free(list->words);
    list->words = NULL;
    list->count = 0;
}

const char *wordlist_random(const WordList *list) {
    if (!list || list->count == 0) return NULL;
    return list->words[rand() % list->count];
}