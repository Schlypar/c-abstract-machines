#ifndef __LIST_H__
#define __LIST_H__

#include <assert.h>
#include <stdbool.h>

#include "arena.h"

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
bool list_append(list_t *l, struct arena *arena, char ch);
bool list_prepend(list_t *l, struct arena *arena, char ch);

#endif // __LIST_H__
