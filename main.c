#include <stdio.h>
#include "tokens.h"
#include "ast.h"

FILE *input;

extern Token current;
extern void next_token();

ASTNode* parse_statement();
void generate(ASTNode*);

int main(){

    input=fopen("input.tc","r");

    next_token();

    ASTNode* root=parse_statement();

    generate(root);

    return 0;
}
