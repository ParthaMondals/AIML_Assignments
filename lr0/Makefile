CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra
SRC    = lr0_parser.c grammar.c items.c closure.c goto.c canonical.c dfa.c table.c parser.c

lr0_parser: $(SRC) $(wildcard *.h)
	$(CC) $(CFLAGS) $(SRC) -o $@

test: lr0_parser
	mkdir -p output
	for f in input/*.txt; do ./lr0_parser $$f output/$$(basename $$f .txt)_output.txt; done

clean:
	rm -f lr0_parser lr0_parser.exe
