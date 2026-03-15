#include <stdio.h>
#include "ast.h"

void generate(ASTNode* node){

    if(!node) return;

    switch(node->type){

        case AST_NUMBER:
            printf("PUSH %d\n",node->value);
            break;

        case AST_VAR:
            printf("LOAD %s\n",node->name);
            break;

        case AST_BINOP:

            generate(node->left);
            generate(node->right);

            switch(node->op){
                case '+': printf("ADD\n"); break;
                case '-': printf("SUB\n"); break;
                case '*': printf("MUL\n"); break;
                case '/': printf("DIV\n"); break;
            }
            break;

        case AST_ASSIGN:

            generate(node->left);
            printf("STORE %s\n",node->name);
            break;

        case AST_RETURN:

            generate(node->left);
            printf("RET\n");
            break;
    }
}
