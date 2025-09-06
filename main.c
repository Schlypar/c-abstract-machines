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
    tape_fill(&tape, arena, "let_govno_leak_through_pipes");

    turing_rule_t rule = turing_rule_from_string("qb -> qar");
    printf("state: %c%d\nscanned: %c\nnew state: %c%d\nnew cur: %c\nhead action: %d\n",
                                                                        rule.state.symbol,
                                                                        rule.state.index,
                                                                        rule.scanned,
                                                                        rule.new_state.symbol,
                                                                        rule.new_state.index,
                                                                        rule.new_cur,
                                                                        rule.head_action);

    arena_destroy(arena);
    return 0;
}
