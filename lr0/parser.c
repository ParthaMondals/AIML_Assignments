/* parser.c - LR parsing driver with a step-by-step trace */
#include <string.h>
#include "parser.h"

static void stack_text(const int *state, const char *symbol, int top, char *buf)
{
    int i, len = sprintf(buf, "%d", state[0]);

    for (i = 1; i <= top; i++)
        len += sprintf(buf + len, " %c %d", symbol[i], state[i]);
}

static void parse_string(const Grammar *g, const ParseTable *t, const char *str)
{
    int  state[MAX_STACK];
    char symbol[MAX_STACK];
    char input[MAX_LINE + 1], stack[MAX_STACK * 8], text[CELL_TEXT];
    int  top = 0, pos = 0, step, length;

    printf("\n--- Parsing string: \"%s\" ---\n", str);
    printf("%-6s%-29s%-17s%s\n", "Step", "Stack", "Input", "Action");

    /* a lone # stands for the empty string */
    length = strcmp(str, "#") == 0 ? 0 : (int)strlen(str);
    memcpy(input, str, length);
    input[length] = END_MARKER;
    input[length + 1] = '\0';
    state[0] = 0;

    for (step = 1; step <= MAX_STEPS; step++) {
        char a = input[pos];
        const Cell *cell;
        int  count, p, n, target;

        stack_text(state, symbol, top, stack);
        printf("%-6d%-28s %-16s ", step, stack, input + pos);

        if (!memchr(g->terminals, a, g->num_terminals) ||
            (a == END_MARKER && pos < length)) {
            printf("ERROR: symbol is not a terminal of the grammar\n");
            printf("Result: REJECTED\n");
            return;
        }
        cell = &t->action[state[top]][(int)a];
        count = cell_count(cell, g->num_prods);

        if (count == 0) {
            printf("ERROR: empty table entry\n");
            printf("Result: REJECTED\n");
            return;
        }
        if (count > 1) {
            cell_text(cell, g->num_prods, text);
            printf("ERROR: conflict entry [%s]\n", text);
            printf("Result: cannot parse deterministically (table has conflicts)\n");
            return;
        }

        if (cell->shift != NO_STATE) {                      /* SHIFT */
            if (top + 1 >= MAX_STACK) {
                printf("ERROR: stack is full\n");
                break;
            }
            top++;
            symbol[top] = a;
            state[top] = cell->shift;
            pos++;
            printf("Shift '%c', go to state %d\n", a, cell->shift);
        } else if (cell->reduce[0]) {                       /* ACCEPT */
            printf("Accept\n");
            printf("Result: ACCEPTED\n");
            return;
        } else {                                            /* REDUCE */
            for (p = 1; !cell->reduce[p]; p++)
                ;
            n = (int)strlen(g->prod[p].rhs);
            top -= n;                      /* pop |RHS| symbols */
            target = t->go[state[top]][(int)g->prod[p].lhs];
            printf("Reduce by (%d) %c -> %s ; GOTO[%d,%c]=%d\n", p,
                   g->prod[p].lhs, rhs_name(&g->prod[p]), state[top],
                   g->prod[p].lhs, target);
            if (top + 1 >= MAX_STACK)
                break;
            top++;
            symbol[top] = g->prod[p].lhs;
            state[top] = target;
        }
    }
    printf("Result: stopped (stack or step limit reached)\n");
}

void parser_run(const Grammar *g, const ParseTable *t, FILE *in)
{
    char line[MAX_LINE];
    int  count = 0;

    printf("STEP 6: Parsing of input strings\n");
    while (read_line(in, line, sizeof line)) {
        parse_string(g, t, line);
        count++;
    }
    if (count == 0)
        printf("  (no input strings given)\n");
}
