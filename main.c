#include <stdio.h>

#include "alphabet.h"

typedef bool (*step_t)();
typedef struct {
    step_t step_fn;
} Machine;

bool make_step() {
    return true;
}

int main(void) {
    alphabet_t a = {0};
    alphabet_init(&a, 'a', 'b', 'c')

    printf("%d\n", contains(&a, 'a'));
    printf("%d\n", contains(&a, 'b'));
    printf("%d\n", contains(&a, 'c'));

    return 0;
}
