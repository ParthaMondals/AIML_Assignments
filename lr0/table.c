/* table.c - MODULE 6: construct the LR(0) parsing table */
#include <string.h>
#include "table.h"

/* Number of actions in a cell; more than one is a conflict. */
int cell_count(const Cell *cell, int num_prods)
{
    int p, n = (cell->shift != NO_STATE);

    for (p = 0; p < num_prods; p++)
        n += cell->reduce[p];
    return n;
}

/* Text of a cell, e.g. "s3", "r2", "acc" or "s7/r2". */
void cell_text(const Cell *cell, int num_prods, char *buf)
{
    int p, len = 0;

    buf[0] = '\0';
    if (cell->shift != NO_STATE)
        len += sprintf(buf + len, "s%d", cell->shift);
    for (p = 0; p < num_prods; p++) {
        if (!cell->reduce[p])
            continue;
        if (len > 0)
            buf[len++] = '/';
        if (p == 0)
            len += sprintf(buf + len, "acc");
        else
            len += sprintf(buf + len, "r%d", p);
    }
}

void table_build(const Grammar *g, const ItemList *list, const Collection *c,
                 const Dfa *d, ParseTable *t)
{
    int s, i, k;

    memset(t, 0, sizeof *t);
    t->num_states = d->num_states;

    for (s = 0; s < d->num_states; s++) {
        /* shift entries and GOTO entries come from the DFA edges */
        for (k = 0; k < MAX_SYMBOLS; k++) {
            t->action[s][k].shift = NO_STATE;
            t->go[s][k] = NO_STATE;
        }
        for (k = 0; k < g->num_terminals; k++) {
            int a = g->terminals[k];
            t->action[s][a].shift = d->next[s][a];
        }
        for (k = 0; k < g->num_nonterminals; k++) {
            int A = g->nonterminals[k];
            t->go[s][A] = d->next[s][A];
        }

        /* reduce and accept entries come from the completed items */
        for (i = 0; i < list->count; i++) {
            Item it = list->item[i];

            if (!c->state[s].has[i] || item_next_symbol(g, it) != '\0')
                continue;
            if (it.prod == 0)
                t->action[s][END_MARKER].reduce[0] = 1;
            else                      /* LR(0): reduce on EVERY terminal */
                for (k = 0; k < g->num_terminals; k++)
                    t->action[s][(int)g->terminals[k]].reduce[it.prod] = 1;
        }

        for (k = 0; k < g->num_terminals; k++)
            if (cell_count(&t->action[s][(int)g->terminals[k]], g->num_prods) > 1)
                t->num_conflicts++;
    }
}

void table_print(const Grammar *g, const ParseTable *t)
{
    int  s, k, width;
    char text[CELL_TEXT];

    printf("STEP 4: LR(0) parsing table  (s=shift, r=reduce by production no., acc=accept)\n");
    printf("Rule: a completed item [A -> a.] puts r(A->a) in EVERY terminal column.\n\n");

    printf("%-7s|", "State");
    for (k = 0; k < g->num_terminals; k++)
        printf(" %-8c", g->terminals[k]);
    printf("|");
    for (k = 0; k < g->num_nonterminals; k++)
        printf(" %-6c", g->nonterminals[k]);
    printf("\n");

    width = 9 + 9 * g->num_terminals + 7 * g->num_nonterminals;
    for (k = 0; k < width; k++)
        putchar('-');
    printf("\n");

    for (s = 0; s < t->num_states; s++) {
        printf("%-7d|", s);
        for (k = 0; k < g->num_terminals; k++) {
            cell_text(&t->action[s][(int)g->terminals[k]], g->num_prods, text);
            printf(" %-8s", text);
        }
        printf("|");
        for (k = 0; k < g->num_nonterminals; k++) {
            int target = t->go[s][(int)g->nonterminals[k]];

            if (target == NO_STATE)
                printf(" %-6s", "");
            else
                printf(" %-6d", target);
        }
        printf("\n");
    }
    printf("\n");
}

void table_print_conflicts(const Grammar *g, const ParseTable *t)
{
    int  s, k;
    char text[CELL_TEXT];

    printf("STEP 5: Conflict check\n");
    for (s = 0; s < t->num_states; s++) {
        for (k = 0; k < g->num_terminals; k++) {
            const Cell *cell = &t->action[s][(int)g->terminals[k]];

            if (cell_count(cell, g->num_prods) < 2)
                continue;
            cell_text(cell, g->num_prods, text);
            printf("  State %d, symbol '%c': [%s]  -> %s conflict\n", s,
                   g->terminals[k], text,
                   cell->shift != NO_STATE ? "Shift/Reduce" : "Reduce/Reduce");
        }
    }
    if (t->num_conflicts == 0)
        printf("  No conflicts found.\n");
    printf("\nVERDICT: The grammar %s LR(0).\n\n",
           t->num_conflicts == 0 ? "IS" : "is NOT");
}
