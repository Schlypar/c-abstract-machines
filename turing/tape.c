#include "tape.h"

#include <stdbool.h>
#include <string.h>

bool tape_init(tape_t *tape, struct arena *arena) {
    if (!tape) return false;
    if (!arena) return false;

    tape->list = (list_t *)arena_alloc(arena, sizeof(list_t));
    list_init(tape->list);
    list_append(tape->list, arena, '\0');
    assert(tape->list->head != NULL);
    tape->cur = tape->list->head;

    return true;
}

bool tape_fill(tape_t *tape, struct arena *arena, const char *in) {
    if (!tape) return false;
    if (!arena) return false;
    if (!in) return false;
    if (strlen(in) == 0) return true;

    tape->list->head->ch = *in;
    for (const char *it = in + 1; *it != '\0'; it++) {
        if(!list_append(tape->list, arena, *it)) return false;
    }

    return true;
}

bool tape_move_right(tape_t *tape, struct arena *arena) {
    if (!tape) return false;
    if (!arena) return false;

    if (!tape->cur->next) {
        if (!list_append(tape->list, arena, '\0')) return false;
    }
    assert(tape->cur->next != NULL);
    tape->cur = tape->cur->next;

    return true;
}

bool tape_move_left(tape_t *tape, struct arena *arena) {
    if (!tape) return false;
    if (!arena) return false;

    if (!tape->cur->prev) {
        if (!list_prepend(tape->list, arena, '\0')) return false;
    }
    assert(tape->cur->prev != NULL);
    tape->cur = tape->cur->prev;

    return true;
}

char tape_peek_cur(tape_t *tape) {
    return tape->cur->ch;
}

void tape_set_cur(tape_t *tape, char ch) {
    tape->cur->ch = ch;
}
