/* canonical.h - MODULE 4: canonical collection of LR(0) item sets */
#ifndef CANONICAL_H
#define CANONICAL_H

#include "items.h"

#define MAX_STATES 256

typedef struct {
    ItemSet state[MAX_STATES];       /* I0, I1, ... */
    int     count;
} Collection;

void canonical_build(const Grammar *g, const ItemList *list, Collection *c);
int  canonical_find(const Collection *c, const ItemSet *set);  /* -1 if absent */

#endif
