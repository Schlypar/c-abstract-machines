#ifndef __ALPHABET_H__
#define __ALPHABET_H__

#include <stdarg.h>

#define ASCII_CHAR_COUNT 128

typedef struct alphabet {
    bool contains[ASCII_CHAR_COUNT];
} alphabet_t;


static inline void add_chars(bool arr[], ...) {
    va_list args;
    va_start(args, arr);
    int ch;
    while ((ch = va_arg(args, int)) != '\0') {
        arr[ch] = true;
    }
    va_end(args);
    return;
}

#define alphabet_init_va(alphabet, ...) add_chars((alphabet)->contains, __VA_ARGS__, '\0' );

static inline bool alphabet_init(alphabet_t *alphabet, const char* chars) {
    if (!alphabet) return false;
    if (!chars) return false;

    for (char *ch = (char*)chars; *ch != '\0'; ch++) {
        alphabet->contains[(int)*ch] = true;
    }

    return true;
}

static inline bool alphabet_contains(alphabet_t *a, char ch) {
    return a->contains[(int)ch];
}

#endif // __ALPHABET_H__
