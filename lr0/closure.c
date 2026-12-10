/* closure.c - MODULE 2: CLOSURE operation */
#include "closure.h"

/* For every item A -> x.By in the set, add all items B -> .z
   and repeat until nothing new can be added. */
void closure(const Grammar *g, const ItemList *list, ItemSet *set)
{
    int i, j, changed = 1;

    while (changed) {
        changed = 0;
        for (i = 0; i < list->count; i++) {
            char next;

            if (!set->has[i])
                continue;
            next = item_next_symbol(g, list->item[i]);
            if (!is_nonterminal(next))
                continue;
            for (j = 0; j < list->count; j++) {
                Item c = list->item[j];

                if (c.dot == 0 && g->prod[c.prod].lhs == next && !set->has[j]) {
                    set->has[j] = 1;
                    changed = 1;
                }
            }
        }
    }
}
