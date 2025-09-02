#include <stdio.h>

#define __RWLOCK_IMPL__
#include "tape.h"

int main(void) {
    struct arena *arena = arena_create();
    tape_t tape = {0};
    alphabet_t a = {0};
    alphabet_init(&a, 'a', 'b', 'c')
    tape_init(&tape, arena, a);

    printf("list ptr: %p\n cur ptr: %p\n", tape.list, tape.cur);
    assert(tape.cur->next == NULL);

    for (int i = 0; i < 10; i++) {
        if (!tape_move_right(&tape, arena)) return 1;
    }
    for (int i = 0; i < 10; i++) {
        tape_set_cur(&tape, (char)i);
        if (!tape_move_left(&tape, arena)) return 1;
    }
    for (int i = 0; i < 10; i++) {
        if (!tape_move_right(&tape, arena)) return 1;
        printf("%c\n", tape_peek_cur(&tape));
    }

    arena_destroy(arena);
    return 0;
}
