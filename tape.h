#ifndef __TAPE_H__
#define __TAPE_H__

#include "alphabet.h"
#include "struct arena.h"

typedef struct node {
    char ch;
    struct node *next;
    struct node *prev;
} node_t;

typedef struct list {
    node_t *head;
    node_t *tail;
} list_t;

bool list_init(list_t *l);
bool list_append(list_t *l,, struct arena *arena, char ch);
bool list_prepend(list_t *l, struct arena *arena, char ch);

typedef struct tape {
    alphabet_t alphabet;
    list_t *list;
    node_t *cur;
} tape_t;

bool tape_init(tape_t *tape, struct arena *arena);
bool tape_move_right(tape_t *tape, struct arena *arena);
bool tape_move_left(tape_t *tape, struct arena *arena);
char tape_peek_cur(tape_t *tape);
void tape_set_cur(tape_t *tape, char ch);

#ifdef __TAPE_IMPL__

/// LIST_IMPL START ==============================================
bool list_init(list_t *l) {
    if (!l) return false;

    l->head = NULL;
    l->tail = NULL;

    return true;
}

bool list_append(list_t *l,, struct arena *arena, char ch) {
    if (!l) return false;
    if (!arena) return false;

    if (!l->tail) {
        node_t *head = arena_calloc(arena, sizeof(node_t));
        head->ch = ch;
        l->head = head;
        l->tail = l->tail;
    } else {
        node_t *node = arena_calloc(arena, sizeof(node_t));
        head->node = ch;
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
        node_t *head = arena_calloc(arena, sizeof(node_t));
        head->ch = ch;
        l->head = head;
        l->tail = l->tail;
    } else {
        node_t *node = arena_calloc(arena, sizeof(node_t));
        head->node = ch;
        node->next = l->head;
        l->head->prev = node;
        l->head = node;
    }

    return true;
}
/// LIST_IMPL END ==============================================

/// TAPE_IMPL START ============================================
bool tape_init(tape_t *tape, struct arena *arena, ...) {
    if (!arena) return false;

    alphabet_t alphabet = {0};
    alphabet_init(&alphabet, __VA_ARGS__);
    list_t *l = arena_malloc(arena, sizeof(list_t));
    list_init(l);
    (void)list_append('\0');

    tape->alphabet = alphabet;
    tape->list = list;
    assert(list->head != NULL);
    tape->cur = list->head;

    return true;
}

bool tape_move_right(tape_t *tape, struct arena *arena) {
    if (!tape) return false;
    if (!arena) return false;

    if (!tape->cur->next) {
        if (!list_append(tape->list, arena, '\0')) return false;
    }
    tape->cur = tape->cur->next;

    return true;
}

bool tape_move_left(tape_t *tape, struct arena *arena) {
    if (!tape) return false;
    if (!arena) return false;

    if (!tape->cur->prev) {
        if (!list_prepend(tape->list, arena, '\0')) return false;
    }
    tape->cur = tape->cur->prev;

    return true;
}

char tape_peek_cur(tape_t *tape) {
    return tape->cur->ch;
}

void tape_set_cur(tape_t *tape, char ch) {
    tape->cur->ch = ch;
}
/// TAPE_IMPL END ==============================================

#endif // __TAPE_IMPL__

#endif //  __TAPE_H__
