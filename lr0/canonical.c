/* canonical.c - MODULE 4: canonical collection of LR(0) item sets */
#include <string.h>
#include "canonical.h"
#include "closure.h"
#include "goto.h"

int canonical_find(const Collection *c, const ItemSet *set)
{
    int i;

    for (i = 0; i < c->count; i++)
        if (memcmp(&c->state[i], set, sizeof *set) == 0)
            return i;
    return -1;
}

void canonical_build(const Grammar *g, const ItemList *list, Collection *c)
{
    char symbols[MAX_SYMBOLS];
    int  n = grammar_symbols(g, symbols);
    int  s, x;
    ItemSet next;

    /* I0 = CLOSURE({ S' -> .S }); item 0 is S' -> .S */
    memset(&c->state[0], 0, sizeof c->state[0]);
    c->state[0].has[0] = 1;
    closure(g, list, &c->state[0]);
    c->count = 1;

    /* c->count grows inside the loop until no new set appears */
    for (s = 0; s < c->count; s++) {
        for (x = 0; x < n; x++) {
            if (!goto_set(g, list, &c->state[s], symbols[x], &next))
                continue;
            if (canonical_find(c, &next) < 0) {
                if (c->count >= MAX_STATES)
                    die("too many DFA states");
                c->state[c->count++] = next;
            }
        }
    }
}
