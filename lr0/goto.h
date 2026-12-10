/* goto.h - MODULE 3: GOTO operation */
#ifndef GOTO_H
#define GOTO_H

#include "items.h"

/* to = GOTO(from, symbol). Returns 0 if the result is empty. */
int goto_set(const Grammar *g, const ItemList *list, const ItemSet *from,
             char symbol, ItemSet *to);

#endif
