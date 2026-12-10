/* dfa.h - MODULE 5: build the DFA */
#ifndef DFA_H
#define DFA_H

#include "canonical.h"

#define NO_STATE (-1)

typedef struct {
    int next[MAX_STATES][MAX_SYMBOLS];   /* next[state][symbol] */
    int num_states;
} Dfa;

void dfa_build(const Grammar *g, const ItemList *list, const Collection *c, Dfa *d);
void dfa_print_states(const Grammar *g, const ItemList *list,
                      const Collection *c, const Dfa *d);
void dfa_print_transitions(const Grammar *g, const Dfa *d);

#endif
