#include <stdio.h>
#include <stdbool.h>

#define __RWLOCK_IMPL__
#include "arena.h"

#include "turing/tape.h"
#include "turing/rule.h"

int main(void) {
    struct arena *arena = arena_create();
    tape_t tape = {0};
    alphabet_t a = {0};
    (void)alphabet_init(&a, "abc");
    tape_init(&tape, arena);

    turing_rule_t rule = turing_rule_from_string("q1bq2ar");
    printf("state: %s\nscanned: %c\nnew state: %s\nnew cur: %c\nhead action: %c\n",
                                                                        rule.state,
                                                                        rule.scanned,
                                                                        rule.new_state,
                                                                        rule.new_cur,
                                                                        rule.head_action);

    arena_destroy(arena);
    return 0;
}
