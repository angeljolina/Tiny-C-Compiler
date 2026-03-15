all:
	gcc main.c lexer.c parser.c codegen.c -o compiler

run:
	./compiler
