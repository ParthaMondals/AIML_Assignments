/* table.h - MODULE 6: construct the LR(0) parsing table */
#ifndef TABLE_H
#define TABLE_H

#include <stddef.h>
#include "dfa.h"

#define CELL_TEXT 512

typedef struct {
    int shift;                        /* target state or NO_STATE */
    unsigned char reduce[MAX_PRODS];  /* reduce[0] means accept */
} Cell;

typedef struct {
    Cell action[MAX_STATES][MAX_SYMBOLS];
    int  go[MAX_STATES][MAX_SYMBOLS];     /* GOTO part of the table */
    int  num_states;
    int  num_conflicts;
} ParseTable;

void table_build(const Grammar *g, const ItemList *list, const Collection *c,
                 const Dfa *d, ParseTable *t);
int  cell_count(const Cell *cell, int num_prods);
void cell_text(const Cell *cell, int num_prods, char *buf);
void table_print(const Grammar *g, const ParseTable *t);
void table_print_conflicts(const Grammar *g, const ParseTable *t);

#endif
