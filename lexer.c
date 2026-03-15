#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "tokens.h"

extern FILE *input;

Token current;

void next_token() {
    int c;

    while ((c = fgetc(input)) != EOF) {

        if (isspace(c)) continue;

        if (isalpha(c)) {
            int i=0;
            current.text[i++]=c;

            while (isalnum(c=fgetc(input)))
                current.text[i++]=c;

            current.text[i]=0;
            ungetc(c,input);

            if(strcmp(current.text,"int")==0)
                current.type=TOKEN_INT;
            else if(strcmp(current.text,"return")==0)
                current.type=TOKEN_RETURN;
            else
                current.type=TOKEN_IDENTIFIER;

            return;
        }

        if (isdigit(c)) {
            int val=c-'0';

            while(isdigit(c=fgetc(input)))
                val=val*10+(c-'0');

            ungetc(c,input);

            current.type=TOKEN_NUMBER;
            current.value=val;
            return;
        }

        switch(c){

            case '+': current.type=TOKEN_PLUS; return;
            case '-': current.type=TOKEN_MINUS; return;
            case '*': current.type=TOKEN_MUL; return;
            case '/': current.type=TOKEN_DIV; return;
            case '=': current.type=TOKEN_ASSIGN; return;
            case ';': current.type=TOKEN_SEMI; return;
            case '(': current.type=TOKEN_LPAREN; return;
            case ')': current.type=TOKEN_RPAREN; return;
            case '{': current.type=TOKEN_LBRACE; return;
            case '}': current.type=TOKEN_RBRACE; return;
        }
    }

    current.type=TOKEN_EOF;
}
