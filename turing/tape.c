#include "tape.h"

#include <string.h>

/// LIST_IMPL START ==============================================
bool list_init(list_t *l) {
    if (!l) return false;

    l->head = NULL;
    l->tail = NULL;

    return true;
}

bool list_append(list_t *l, struct arena *arena, char ch) {
    if (!l) return false;
    if (!arena) return false;

    if (!l->tail) {
        node_t *head = (node_t *)arena_calloc(arena, sizeof(node_t));
        head->ch = ch;
        head->prev = NULL;
        head->next = NULL;
        l->head = head;
        l->tail = l->head;
    } else {
        node_t *node = (node_t *)arena_calloc(arena, sizeof(node_t));
        node->next = NULL;
        node->ch = ch;
        node->prev = l->tail;
        l->tail->next = node;
        l->tail = node;
    }

    return true;
}

bool list_prepend(list_t *l, struct arena *arena, char ch) {
    if (!l) return false;
    if (!arena) return false;

    if (!l->head) {
        node_t *head = (node_t *)arena_calloc(arena, sizeof(node_t));
        head->prev = NULL;
        head->next = NULL;
        head->ch = ch;
        l->head = head;
        l->tail = l->head;
    } else {
        node_t *node = (node_t *)arena_calloc(arena, sizeof(node_t));
        node->ch = ch;
        node->prev = NULL;
        node->next = l->head;
        l->head->prev = node;
        l->head = node;
    }

    return true;
}
/// LIST_IMPL END ==============================================

/// TAPE_IMPL START ============================================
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
/// TAPE_IMPL END ==============================================
