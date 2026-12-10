/* grammar.h - read the grammar, augment it and collect its symbols */
#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stdio.h>

#define MAX_PRODS   100
#define MAX_RHS      32
#define MAX_SYMBOLS 128        /* every symbol is a single ASCII character */
#define MAX_LINE    256

#define AUG_START     1        /* internal code for S' */
#define END_MARKER  '$'
#define EPSILON     '#'

typedef struct {
    char lhs;
    char rhs[MAX_RHS + 1];     /* "" means an epsilon production */
} Production;

typedef struct {
    Production prod[MAX_PRODS];            /* prod[0] is S' -> start */
    int  num_prods;
    char terminals[MAX_SYMBOLS];           /* sorted, '$' is last */
    int  num_terminals;
    char nonterminals[MAX_SYMBOLS];        /* sorted, without S' */
    int  num_nonterminals;
    char start;
} Grammar;

void die(const char *message);
int  read_line(FILE *in, char *buf, int size);   /* skips blanks, comments */
void grammar_read(Grammar *g, FILE *in);
void grammar_print(const Grammar *g);
int  grammar_symbols(const Grammar *g, char *out);
int  is_nonterminal(char c);
const char *symbol_name(char c);
const char *rhs_name(const Production *p);

#endif
