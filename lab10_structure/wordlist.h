#ifndef WORDLIST_H
#define WORDLIST_H

#include <stddef.h>

typedef struct {
    char  **words;   /* каждая строка — WORD_LEN*2 байт UTF-8 + '\0' */
    size_t  count;
} WordList;

int  wordlist_load(const char *filename, WordList *out, char *err, size_t err_size);
void wordlist_free(WordList *list);
const char *wordlist_random(const WordList *list);

#endif