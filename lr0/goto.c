/* goto.c - MODULE 3: GOTO operation */
#include <string.h>
#include "goto.h"
#include "closure.h"

int goto_set(const Grammar *g, const ItemList *list, const ItemSet *from,
             char symbol, ItemSet *to)
{
    int i, found = 0;

    memset(to, 0, sizeof *to);
    for (i = 0; i < list->count; i++) {
        if (from->has[i] && item_next_symbol(g, list->item[i]) == symbol) {
            to->has[i + 1] = 1;          /* move the dot past the symbol */
            found = 1;
        }
    }
    if (found)
        closure(g, list, to);
    return found;
}
