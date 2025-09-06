#include "rule.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

turing_rule_t turing_rule_from_string(const char *in) {
    turing_rule_t result = {0};
    const char* it = in;

    result.state.symbol = *it;
    it++;
    if (*it != ' ' && isdigit(*it)) {
        char *endptr = (char *)it + 1;
        result.state.index = strtol(it, &endptr, 10);
        it++;
    } else {
        result.state.index = -1;
    }

    while (*it != '\0' && *it == ' ') it++;
    result.scanned = *it;
    it++;
    while (*it != '\0' && *it == ' ') it++;
    if (*it == '-') it++;
    if (*it == '>') it++;
    while (*it != '\0' && *it == ' ') it++;

    result.new_state.symbol = *it;
    it++;

    if (*it != ' ' && isdigit(*it)) {
        char *endptr = (char *)it + 1;
        result.new_state.index = strtol(it, &endptr, 10);
        it++;
    } else {
        result.new_state.index = -1;
    }

    while (*it != '\0' && *it == ' ') it++;
    result.new_cur = *it;
    it++;

    if (*it == ' ') it++;
    switch (*it) {
        case 'L':
        case 'l':
            result.head_action = LEFT;
            break;
        case 'R':
        case 'r':
            result.head_action = RIGHT;
            break;
        case 'H':
        case 'h':
            result.head_action = HALT;
            break;
        default:
            result.head_action = ERROR;
            break;
    }
    it++;

    if (*it != '\0') {
        fprintf(stderr, "%s: %s\n", "Warning: probably incorrect format", in);
    }

    return result;
}

bool turing_ruleset_init(turing_ruleset_t *rs, turing_rule_t *rules, size_t rule_count) {
    if (!rs) return false;
    if (!rules) return false;

    rs->rules = rules;
    rs->count = rule_count;

    return true;
}

const turing_rule_t* turing_ruleset_get_rule(turing_ruleset_t *rs, turing_state_t state, char scanned) {
    if (!rs) return NULL;

    for (size_t i = 0; i < rs->count; i++) {
        turing_rule_t rule = rs->rules[i];
        if (rule.state.symbol == state.symbol
            && rule.state.index == state.index
            && rule.scanned == scanned) {
            return &rs->rules[i];
        }
    }

    return NULL;
}
