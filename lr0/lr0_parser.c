/* lr0_parser.c - main program: calls the modules in order.
 *
 * Usage:  lr0_parser [input_file [output_file]]
 * Input:  one production per line (A->aA|b, # = epsilon), then a line %%,
 *         then one string to parse per line. Lines starting // are comments.
 */
#include <stdlib.h>
#include "parser.h"

int main(int argc, char *argv[])
{
    /* static: these structures are too large for the stack */
    static Grammar    grammar;
    static ItemList   items;
    static Collection collection;
    static Dfa        dfa;
    static ParseTable table;
    FILE *in = stdin;

    if (argc > 3) {
        fprintf(stderr, "Usage: %s [input_file [output_file]]\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (argc >= 2) {
        in = fopen(argv[1], "r");
        if (!in)
            die("cannot open the input file");
    } else {
        fprintf(stderr, "Enter productions (e.g. A->aA|b, # = epsilon), then %%%%,\n"
                        "then strings to parse. End with Ctrl+D (Windows: Ctrl+Z, Enter).\n");
    }

    grammar_read(&grammar, in);
    if (argc == 3 && !freopen(argv[2], "w", stdout))
        die("cannot open the output file");

    printf("==============================================================\n");
    printf("        LR(0) DFA AND PARSING TABLE CONSTRUCTION\n");
    printf("==============================================================\n\n");
    grammar_print(&grammar);                                   /* STEP 1 */

    items_create(&grammar, &items);                            /* module 1 */
    canonical_build(&grammar, &items, &collection);            /* modules 2-4 */
    dfa_build(&grammar, &items, &collection, &dfa);            /* module 5 */
    dfa_print_states(&grammar, &items, &collection, &dfa);     /* STEP 2 */
    dfa_print_transitions(&grammar, &dfa);                     /* STEP 3 */

    table_build(&grammar, &items, &collection, &dfa, &table);  /* module 6 */
    table_print(&grammar, &table);                             /* STEP 4 */
    table_print_conflicts(&grammar, &table);                   /* STEP 5 */

    parser_run(&grammar, &table, in);                          /* STEP 6 */

    if (in != stdin)
        fclose(in);
    return EXIT_SUCCESS;
}
