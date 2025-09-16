#include "machine.h"
#include "tape.h"
#include <stdio.h>


int turingm_init(struct arena *a,
    tape_t *t, alphabet_t *ta,
    turing_ruleset_t *rs, alphabet_t *ra,
    turing_machine_t *m)
{
    int error = 0;
    if (!m || !t || !ta || !rs || !ra || !a)
    {
        return -1;
    }
    for (size_t i = 0; !error && i < rs->count; i++)
    {
        error = !alphabet_contains(ra, rs->rules[i].scanned);
    }
    if (t->list && t->list->head && !error)
    {
        for (node_t *node = t->list->head; !error && node; node = node->next)
        {
            error = !alphabet_contains(ta, node->ch);
        }
    }
    else
    {
        error = true;
    }
    if (!error)
    {
        m->arena = a;
        m->tape = t;
        m->tape_alphabet = ta;
        m->ruleset = rs;
        m->ruleset_alphabet = ra;
        m->state[0] = '\0';
        m->state[1] = '\0';
        m->state[2] = '\0';
        m->pos = 0;
    }
    return error;
}

inline static int turingm_set_state(turing_machine_t *m, const char state[3])
{
    m->state[0] = state[0];
    m->state[1] = state[1];
    m->state[2] = state[2];
    return 0;
}

int turingm_set_initial_state(turing_machine_t *m, char state[3])
{
    return turingm_set_state(m, state);
}

bool turingm_step(turing_machine_t *m, bool *error)
{
    bool end_step = false;
    const turing_rule_t *rule = turing_ruleset_get_rule(m->ruleset, m->state,
        tape_peek_cur(m->tape));
    if (!rule)
    {
        printf("No rule for state %s and symbol %c\n", m->state, tape_peek_cur(m->tape));
        end_step = true;
        *error = true;
    }
    else
    {
        tape_set_cur(m->tape, rule->new_cur);
        printf("New current symbol %c ", rule->new_cur);
        turingm_set_state(m, rule->new_state);
        printf("with state %s and ", rule->new_state);
        switch (rule->head_action)
        {
            case 'L':
                *error = tape_move_left(m->tape, m->arena);
                m->pos--;
                printf("tape move left with pos=%d\n", m->pos);
                break;
            case 'R':
                *error = tape_move_right(m->tape, m->arena);
                m->pos++;
                printf("tape move right with pos=%d\n", m->pos);
                break;
            case 'N':
                printf("tape move no change with pos=%d\n", m->pos);
                break;
            case 'B':
                printf("break with pos=%d\n", m->pos);
                end_step = true;
                break;
            default:
                printf("unknown action %c\n", rule->head_action);
                *error = true;
                end_step = true;
                break;
        }
    }

    return end_step;
}

bool turingm_run(turing_machine_t *m)
{
    bool end = false;
    bool error = false;
    while (!end)
    {
        end = turingm_step(m, &error);
    }
    return error;
}
