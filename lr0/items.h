/* items.h - MODULE 1: create LR(0) items */
#ifndef ITEMS_H
#define ITEMS_H

#include "grammar.h"

#define MAX_ITEMS 512

typedef struct {
    int prod;                    /* production number */
    int dot;                     /* position of the dot in the RHS */
} Item;

typedef struct {
    Item item[MAX_ITEMS];        /* every LR(0) item of the grammar */
    int  count;
} ItemList;

typedef struct {
    unsigned char has[MAX_ITEMS]; /* has[i] = 1 if item i is in the set */
} ItemSet;

void items_create(const Grammar *g, ItemList *list);
char item_next_symbol(const Grammar *g, Item it);  /* '\0' if complete */
int  item_is_kernel(Item it);
void item_print(const Grammar *g, Item it);

#endif
