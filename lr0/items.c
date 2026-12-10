/* items.c - MODULE 1: create LR(0) items */
#include <string.h>
#include "items.h"

/* Items of one production are stored next to each other, so moving the
   dot of item i one place to the right always gives item i + 1. */
void items_create(const Grammar *g, ItemList *list)
{
    int p, dot;

    list->count = 0;
    for (p = 0; p < g->num_prods; p++) {
        int length = (int)strlen(g->prod[p].rhs);

        for (dot = 0; dot <= length; dot++) {
            if (list->count >= MAX_ITEMS)
                die("too many LR(0) items");
            list->item[list->count].prod = p;
            list->item[list->count].dot = dot;
            list->count++;
        }
    }
}

char item_next_symbol(const Grammar *g, Item it)
{
    return g->prod[it.prod].rhs[it.dot];
}

/* Kernel items: S' -> .S and every item whose dot is not at the left end. */
int item_is_kernel(Item it)
{
    return it.prod == 0 || it.dot > 0;
}

void item_print(const Grammar *g, Item it)
{
    const Production *p = &g->prod[it.prod];

    printf("[%s -> %.*s.%s]", symbol_name(p->lhs), it.dot, p->rhs,
           p->rhs + it.dot);
}
