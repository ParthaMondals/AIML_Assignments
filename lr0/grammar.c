/* grammar.c - grammar input and augmentation */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "grammar.h"

void die(const char *message)
{
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

/* Read the next useful line with all white space removed.
   Empty lines and // comment lines are skipped. Returns 0 at end of file. */
int read_line(FILE *in, char *buf, int size)
{
    char raw[MAX_LINE];

    while (fgets(raw, sizeof raw, in)) {
        int i, n = 0;

        if (!strchr(raw, '\n') && !feof(in))
            die("input line is too long");
        /* skip the UTF-8 byte order mark that some editors add */
        i = strncmp(raw, "\xEF\xBB\xBF", 3) == 0 ? 3 : 0;
        for (; raw[i] && n < size - 1; i++)
            if (!isspace((unsigned char)raw[i]))
                buf[n++] = raw[i];
        buf[n] = '\0';
        if (n > 0 && strncmp(buf, "//", 2) != 0)
            return 1;
    }
    return 0;
}

int is_nonterminal(char c)
{
    return (c >= 'A' && c <= 'Z') || c == AUG_START;
}

const char *symbol_name(char c)
{
    static char names[MAX_SYMBOLS][2];

    if (c == AUG_START)
        return "S'";
    names[(int)c][0] = c;
    return names[(int)c];
}

const char *rhs_name(const Production *p)
{
    return p->rhs[0] ? p->rhs : "#";
}

static void add_production(Grammar *g, char lhs, const char *rhs)
{
    int i;

    if (rhs[0] == '\0')
        die("empty alternative (write # for epsilon)");
    if (strlen(rhs) > MAX_RHS)
        die("right-hand side is too long");
    if (strcmp(rhs, "#") == 0)
        rhs = "";
    for (i = 0; rhs[i]; i++) {
        unsigned char c = (unsigned char)rhs[i];
        if (c < 33 || c > 126)
            die("only printable ASCII symbols are allowed");
        if (c == EPSILON || c == END_MARKER)
            die("# must stand alone, and $ is reserved");
    }
    for (i = 1; i < g->num_prods; i++)          /* ignore duplicates */
        if (g->prod[i].lhs == lhs && strcmp(g->prod[i].rhs, rhs) == 0)
            return;
    if (g->num_prods >= MAX_PRODS)
        die("too many productions");
    g->prod[g->num_prods].lhs = lhs;
    strcpy(g->prod[g->num_prods].rhs, rhs);
    g->num_prods++;
}

static void collect_symbols(Grammar *g)
{
    int used[MAX_SYMBOLS] = {0}, defined[MAX_SYMBOLS] = {0};
    int p, i, c;

    for (p = 1; p < g->num_prods; p++) {
        used[(int)g->prod[p].lhs] = defined[(int)g->prod[p].lhs] = 1;
        for (i = 0; g->prod[p].rhs[i]; i++)
            used[(int)g->prod[p].rhs[i]] = 1;
    }
    for (c = 0; c < MAX_SYMBOLS; c++) {         /* ASCII order = sorted */
        if (!used[c])
            continue;
        if (is_nonterminal((char)c)) {
            if (!defined[c]) {
                fprintf(stderr, "Non-terminal %c has no production.\n", c);
                die("incomplete grammar");
            }
            g->nonterminals[g->num_nonterminals++] = (char)c;
        } else {
            g->terminals[g->num_terminals++] = (char)c;
        }
    }
    g->terminals[g->num_terminals++] = END_MARKER;
}

/* Productions are read until a line "%%" or end of file. */
void grammar_read(Grammar *g, FILE *in)
{
    char line[MAX_LINE];

    memset(g, 0, sizeof *g);
    g->num_prods = 1;                           /* slot 0 is for S' -> S */

    while (read_line(in, line, sizeof line)) {
        char *alt, *bar;

        if (strcmp(line, "%%") == 0)
            break;
        if (!(line[0] >= 'A' && line[0] <= 'Z') || strncmp(line + 1, "->", 2) != 0)
            die("a production must look like A->xyz (A is an upper-case letter)");
        for (alt = line + 3; ; alt = bar + 1) {
            bar = strchr(alt, '|');
            if (bar)
                *bar = '\0';
            add_production(g, line[0], alt);
            if (!bar)
                break;
        }
    }
    if (g->num_prods == 1)
        die("no productions found");

    g->start = g->prod[1].lhs;
    g->prod[0].lhs = AUG_START;
    g->prod[0].rhs[0] = g->start;
    g->prod[0].rhs[1] = '\0';
    collect_symbols(g);
}

/* All grammar symbols in GOTO order: non-terminals first, then terminals. */
int grammar_symbols(const Grammar *g, char *out)
{
    int i, n = 0;

    for (i = 0; i < g->num_nonterminals; i++)
        out[n++] = g->nonterminals[i];
    for (i = 0; i < g->num_terminals; i++)
        if (g->terminals[i] != END_MARKER)
            out[n++] = g->terminals[i];
    return n;
}

void grammar_print(const Grammar *g)
{
    int i;

    printf("STEP 1: Augmented grammar (productions numbered)\n");
    for (i = 0; i < g->num_prods; i++)
        printf("  (%d)  %s -> %s\n", i, symbol_name(g->prod[i].lhs),
               rhs_name(&g->prod[i]));

    printf("\nTerminals     :");
    for (i = 0; i < g->num_terminals; i++)
        printf(" %c", g->terminals[i]);
    printf("\nNon-terminals :");
    for (i = 0; i < g->num_nonterminals; i++)
        printf(" %c", g->nonterminals[i]);
    printf(" S'\nStart symbol  : %c\n\n", g->start);
}
