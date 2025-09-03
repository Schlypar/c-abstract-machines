#include <stdio.h>
#include <stdbool.h>

#include "arena.h"

#define __RWLOCK_IMPL__
#include "turing/tape.h"

int main(void) {
    struct arena *arena = arena_create();
    tape_t tape = {0};
    alphabet_t a = {0};
    (void)alphabet_init(&a, "abc");
    tape_init(&tape, arena, a);

    for (int i = 0; i < 10; i++) {
        if (!tape_move_right(&tape, arena)) return 1;
    }
    for (int i = 0; i < 10; i++) {
        tape_set_cur(&tape, 'a');
        if (!tape_move_left(&tape, arena)) return 1;
    }
    for (int i = 0; i < 10; i++) {
        if (!tape_move_right(&tape, arena)) return 1;
        printf("%c\n", tape_peek_cur(&tape));
    }

    bool all_is_in_order = tape_symbols_in_alphabet(&tape);
    assert(all_is_in_order == true);

    arena_destroy(arena);
    return 0;
}
