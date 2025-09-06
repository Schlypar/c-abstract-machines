#ifndef __TURING_RULE_H__
#define __TURING_RULE_H__

#include <stdbool.h>
#include <stdlib.h>
#include <assert.h>

#include "../alphabet.h"

/*
* Представляет собой состояние Тьюринг машины вида
* qi, где q это буква, а i это число, которое его индексирует.
* Состояние может быть без индекса.
* */
typedef struct turing_state {
    /*
    * Буква, которая приписывается каждому состоянию.
    * */
    char symbol;
    /*
    * Индекс состояния. В случае отсутствия индекса поле будет заполнено -1.
    * */
    int index;
} turing_state_t;

typedef enum turing_machine_action {
    LEFT = 0,
    RIGHT,
    HALT,
    ERROR
} turing_machine_action_t;

/*
* Представляет структуру правила Тьюринг машины, вида
*  Ai ai -> Bi bi Di
*  где Ai, Bi принадлежат алфавиту состояний,
*  ai, bi принадлежат алфавиту символов ленты,
*  Di - действие головки (L - влево, R - вправо, H - остановка, O - ошибка)
* */
typedef struct turing_rule {
    /*
    * Испаользуется для поиска правила вместе с scanned.
    * Ai: state = { symbol = 'A', index = i }, где i - это цифра.
    * */
    turing_state_t state;
    /*
    * Заранее записанный в правило символ, при прочтении которого
    * должно применится правило
    *
    * Используется для поиска правила вместе с state[3].
    * ai: scanned = 'a', ai принадлежит множеству символов, например {a, b, ...}
    * */
    char scanned;
    /*
    * Новое состояние машины после применения этого правила.
    * Bi: new_state = { symbol = 'B', index = i}, где i - это цифра.
    * */
    turing_state_t new_state;
    /*
     * Новый символ на ленте после применения этого правила.
     *
     * bi: new_cur = 'b', bi принадлежит множеству символов, например {a, b, ...}
     * */
    char new_cur;
    /*
    * Действие головки машины после применения этого правила.
    *
    * Di: head_action = 'di', где di принадлежит множеству {L, R, H, O}
    * */
    turing_machine_action_t head_action;
} turing_rule_t;

turing_rule_t turing_rule_from_string(const char *in);

typedef struct turing_ruleset {
    turing_rule_t *rules;
    size_t count;
} turing_ruleset_t;

bool turing_ruleset_init(turing_ruleset_t *rs, turing_rule_t *rules, size_t rule_count);
const turing_rule_t* turing_ruleset_get_rule(turing_ruleset_t *rs, turing_state_t state, char scanned);


#endif // __TURING_RULE_H__
