#include "list.h"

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
