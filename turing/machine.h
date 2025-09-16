#ifndef __MACHINE_H__
#define __MACHINE_H__

#include "rule.h"
#include "tape.h"
#include "../arena.h"
#include "../alphabet.h"


// почему бы не так сделать?
// struct state
// {
//     char symbol, number;
// };
//это позволило бы делать присвоение нормальное, а также абстрагировало бы от реализации


//если хочешь сделать хронологию действий, тебе придется сделать нормальный список (почти)

//сделай enum по движению каретки вместо L, R и еще чего-то там

// сделай функцию типо полностью задать строчку в tape

struct turing_machine
{
    struct arena *arena;

    /* tape and ruleset alphabets for validation */
    alphabet_t *tape_alphabet, *ruleset_alphabet;

    /* tape and ruleset */
    tape_t *tape;
    turing_ruleset_t *ruleset;

    /* initial rule from ruleset */
    char state[3];

    int pos;
};

typedef struct turing_machine turing_machine_t;

int turingm_init(struct arena *a,
    tape_t *t, alphabet_t *ta,
    turing_ruleset_t *rs, alphabet_t *ra,
    turing_machine_t *m);

int turingm_set_initial_state(turing_machine_t *m, char state[3]);

bool turingm_step(turing_machine_t *m, bool *error);
bool turingm_run(turing_machine_t *m);

#endif

