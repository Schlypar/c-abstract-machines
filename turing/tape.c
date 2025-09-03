#include "tape.h"

#include <string.h>

bool tape_init(tape_t *tape, struct arena *arena, alphabet_t alphabet) {
    if (!tape) return false;
    if (!arena) return false;

    tape->list = (list_t *)arena_alloc(arena, sizeof(list_t));
    memcpy(tape->alphabet.contains, alphabet.contains, sizeof(alphabet.contains));
    list_init(tape->list);
    list_append(tape->list, arena, '\0');
    assert(tape->list->head != NULL);
    tape->cur = tape->list->head;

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

bool tape_symbols_in_alphabet(tape_t *tape) {
    if (!tape) return false;
    if (!tape->list) return false;

    node_t *cur = tape->list->head;
    if (!cur) return false;
    do {
        if (cur->ch != '\0' && !alphabet_contains(&tape->alphabet, cur->ch)) return false;
        cur = cur->next;
    } while (cur->next);

    return true;
}
