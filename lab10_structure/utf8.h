#ifndef UTF8_H
#define UTF8_H

#include <stdbool.h>
#include <stddef.h>

/* Длина строки в UTF-8-символах (не байтах). */
size_t utf8_strlen(const char *s);

/* true, если s — ровно n_chars кириллических UTF-8-букв. */
bool   utf8_is_cyrillic_word(const char *s, size_t n_chars);

/* true, если s[0..1] — один кириллический UTF-8-символ. */
bool   utf8_is_cyrillic_pair(const char *s);

/* Приводит 2-байтовую кириллическую букву к верхнему регистру на месте. */
void   utf8_to_upper_cyrillic(char *pair);

#endif
