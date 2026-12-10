/* parser.h - shift-reduce parsing of input strings using the table */
#ifndef PARSER_H
#define PARSER_H

#include "table.h"

#define MAX_STACK 256
#define MAX_STEPS 2000

void parser_run(const Grammar *g, const ParseTable *t, FILE *in);

#endif
