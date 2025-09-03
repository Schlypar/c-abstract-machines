#include "rule.h"
#include <ctype.h>
#include <stdio.h>

turing_rule_t turing_rule_from_string(const char *in) {
    turing_rule_t result = {0};
    const char* it = in;

    result.state[0] = *it;
    it++;
    if (*it != ' ' && isdigit(*it)) {
        result.state[1] = *it;
        result.state[2] = '\0';
        it++;
    } else {
        result.state[1] = '\0';
    }
    while (*it != '\0' && *it == ' ') it++;
    result.scanned = *it;
    it++;
    while (*it != '\0' && *it == ' ') it++;
    if (*it == '-') it++;
    if (*it == '>') it++;
    while (*it != '\0' && *it == ' ') it++;
    result.new_state[0] = *it;
    it++;
    if (*it != ' ' && isdigit(*it)) {
        result.new_state[1] = *it;
        result.new_state[2] = '\0';
        it++;
    } else {
        result.new_state[1] = '\0';
    }
    while (*it != '\0' && *it == ' ') it++;
    result.new_cur = *it;
    it++;

    if (*it == ' ') it++;
    result.head_action = *it;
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

const turing_rule_t* turing_ruleset_get_rule(turing_ruleset_t *rs, char state[3], char scanned) {
    if (!rs) return NULL;

    for (size_t i = 0; i < rs->count; i++) {
        turing_rule_t rule = rs->rules[i];
        if (rule.state == state && rule.scanned == scanned) {
            return &rs->rules[i];
        }
    }

    return NULL;
}
