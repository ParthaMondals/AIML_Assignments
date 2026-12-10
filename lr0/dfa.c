/* dfa.c - MODULE 5: build the DFA (states = item sets, edges = GOTO) */
#include "dfa.h"
#include "goto.h"

void dfa_build(const Grammar *g, const ItemList *list, const Collection *c, Dfa *d)
{
    char symbols[MAX_SYMBOLS];
    int  n = grammar_symbols(g, symbols);
    int  s, x;
    ItemSet target;

    d->num_states = c->count;
    for (s = 0; s < c->count; s++) {
        for (x = 0; x < MAX_SYMBOLS; x++)
            d->next[s][x] = NO_STATE;
        for (x = 0; x < n; x++)
            if (goto_set(g, list, &c->state[s], symbols[x], &target))
                d->next[s][(int)symbols[x]] = canonical_find(c, &target);
    }
}

/* Print the kernel items (kernel = 1) or the closure items (kernel = 0). */
static void print_items(const Grammar *g, const ItemList *list,
                        const ItemSet *set, int kernel)
{
    int i, first = 1;

    for (i = 0; i < list->count; i++) {
        if (!set->has[i] || item_is_kernel(list->item[i]) != kernel)
            continue;
        if (first)
            printf(kernel ? "  Kernel items:\n" : "  Items added by closure:\n");
        first = 0;
        printf("    ");
        item_print(g, list->item[i]);
        printf("\n");
    }
}

void dfa_print_states(const Grammar *g, const ItemList *list,
                      const Collection *c, const Dfa *d)
{
    char symbols[MAX_SYMBOLS];
    int  n = grammar_symbols(g, symbols);
    int  s, x, highest = 0;     /* largest state number shown so far */

    printf("STEP 2: Canonical collection of LR(0) item sets (DFA states)\n");
    printf("--------------------------------------------------------------\n");
    for (s = 0; s < d->num_states; s++) {
        int any = 0;

        printf("State I%d:\n", s);
        print_items(g, list, &c->state[s], 1);
        print_items(g, list, &c->state[s], 0);
        printf("  Transitions:\n");
        for (x = 0; x < n; x++) {
            int t = d->next[s][(int)symbols[x]];

            if (t == NO_STATE)
                continue;
            printf("    GOTO(I%d, %c) = I%d   (%s state)\n", s, symbols[x], t,
                   t > highest ? "new" : "existing");
            if (t > highest)
                highest = t;
            any = 1;
        }
        if (!any)
            printf("    (none)\n");
        printf("\n");
    }
    printf("Total number of DFA states: %d\n\n", d->num_states);
}

void dfa_print_transitions(const Grammar *g, const Dfa *d)
{
    char symbols[MAX_SYMBOLS];
    int  n = grammar_symbols(g, symbols);
    int  s, x;

    printf("STEP 3: DFA transition list\n");
    for (s = 0; s < d->num_states; s++)
        for (x = 0; x < n; x++)
            if (d->next[s][(int)symbols[x]] != NO_STATE)
                printf("  I%d --%c--> I%d\n", s, symbols[x],
                       d->next[s][(int)symbols[x]]);
    printf("\n");
}
