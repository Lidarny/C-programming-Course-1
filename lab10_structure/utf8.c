#include "utf8.h"

size_t utf8_strlen(const char *s) {
    if (!s) return 0;
    size_t n = 0;
    for (; *s; ++s)
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

bool utf8_is_cyrillic_pair(const char *s) {
    if (!s) return false;
    unsigned char b1 = (unsigned char)s[0];
    unsigned char b2 = (unsigned char)s[1];
    if (b1 == 0xD0 && b2 == 0x81) return true;                 /* Ё */
    if (b1 == 0xD0 && b2 >= 0x90 && b2 <= 0xAF) return true;   /* А-Я */
    if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xBF) return true;   /* а-п */
    if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F) return true;   /* р-я */
    if (b1 == 0xD1 && b2 == 0x91) return true;                 /* ё */
    return false;
}

bool utf8_is_cyrillic_word(const char *s, size_t n_chars) {
    if (!s || utf8_strlen(s) != n_chars) return false;
    for (size_t i = 0; s[i]; i += 2)
        if (!utf8_is_cyrillic_pair(s + i)) return false;
    return true;
}

void utf8_to_upper_cyrillic(char *pair) {
    if (!pair) return;
    unsigned char b1 = (unsigned char)pair[0], b2 = (unsigned char)pair[1];
    if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xBF) {               /* а-п → А-П */
        pair[1] = (char)(b2 - 0x20); return;
    }
    if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F) {               /* р-я → Р-Я */
        pair[0] = (char)0xD0; pair[1] = (char)(b2 + 0x20); return;
    }
    if (b1 == 0xD1 && b2 == 0x91) {                             /* ё → Ё */
        pair[0] = (char)0xD0; pair[1] = (char)0x81; return;
    }
    /* уже заглавная или не кириллица — не трогаем */
}
