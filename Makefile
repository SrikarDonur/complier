CC     = gcc
CFLAGS = -Wall -Wno-unused-function -Wno-format-truncation -lm

all: compiler

y.tab.c y.tab.h: parser.y
	yacc -d parser.y

lex.yy.c: lexer.l y.tab.h
	flex lexer.l

compiler: lex.yy.c y.tab.c
	$(CC) $(CFLAGS) -o compiler lex.yy.c y.tab.c -lm

run: clean compiler
	./compiler test.lang out
	@echo ""
	@echo ">>> Open out/index.html in your browser"

clean:
	rm -f lex.yy.c y.tab.c y.tab.h compiler
	rm -rf out/

.PHONY: all run clean
