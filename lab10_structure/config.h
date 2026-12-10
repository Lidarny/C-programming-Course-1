#ifndef CONFIG_H
#define CONFIG_H

#define WORD_LEN        5
#define MAX_ATTEMPTS    6
#define RU_ALPHABET_LEN 33   /* 33 буквы × 2 байта UTF-8 */

/* Определяется в game.c; используется в ui.c */
extern const char RU_ALPHABET[];

#endif