#ifndef __TAPE_H__
#define __TAPE_H__

#include <assert.h>
#include <stdbool.h>

#include "../alphabet.h"
#include "../arena.h"
#include "../list.h"

typedef struct tape {
    alphabet_t alphabet;
    list_t *list;
    node_t *cur;
} tape_t;

bool tape_init(tape_t *tape, struct arena *arena, alphabet_t alphabet);
bool tape_move_right(tape_t *tape, struct arena *arena);
bool tape_move_left(tape_t *tape, struct arena *arena);
char tape_peek_cur(tape_t *tape);
void tape_set_cur(tape_t *tape, char ch);
bool tape_symbols_in_alphabet(tape_t *tape);

#endif //  __TAPE_H__
