#ifndef __TURING_RULE_H__
#define __TURING_RULE_H__

#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>

#include "../alphabet.h"

typedef struct turing_rule {
    char state[3];
    char scanned;
    char new_state[3];
    char new_cur;
    char head_action;
} turing_rule_t;

turing_rule_t turing_rule_from_string(const char *in);

typedef struct turing_ruleset {
    turing_rule_t *rules;
    size_t count;
} turing_ruleset_t;

bool turing_ruleset_init(turing_ruleset_t *rs, turing_rule_t *rules, size_t rule_count);
const turing_rule_t* turing_ruleset_get_rule(turing_ruleset_t *rs, char state[3], char scanned);


#endif // __TURING_RULE_H__
