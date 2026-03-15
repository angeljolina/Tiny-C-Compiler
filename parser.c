#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"
#include "ast.h"

extern Token current;
extern void next_token();

ASTNode* create_number(int v){
    ASTNode* n=malloc(sizeof(ASTNode));
    n->type=AST_NUMBER;
    n->value=v;
    return n;
}

ASTNode* create_var(char *name){
    ASTNode* n=malloc(sizeof(ASTNode));
    n->type=AST_VAR;
    strcpy(n->name,name);
    return n;
}

ASTNode* create_binop(char op,ASTNode*l,ASTNode*r){
    ASTNode* n=malloc(sizeof(ASTNode));
    n->type=AST_BINOP;
    n->op=op;
    n->left=l;
    n->right=r;
    return n;
}

ASTNode* create_assign(char*name,ASTNode*expr){
    ASTNode* n=malloc(sizeof(ASTNode));
    n->type=AST_ASSIGN;
    strcpy(n->name,name);
    n->left=expr;
    return n;
}

ASTNode* create_return(ASTNode*e){
    ASTNode* n=malloc(sizeof(ASTNode));
    n->type=AST_RETURN;
    n->left=e;
    return n;
}

ASTNode* parse_factor(){
    ASTNode* node;

    if(current.type==TOKEN_NUMBER){
        node=create_number(current.value);
        next_token();
        return node;
    }

    if(current.type==TOKEN_IDENTIFIER){
        node=create_var(current.text);
        next_token();
        return node;
    }

    return NULL;
}

ASTNode* parse_term(){
    ASTNode* node=parse_factor();

    while(current.type==TOKEN_MUL || current.type==TOKEN_DIV){
        char op = (current.type==TOKEN_MUL)?'*':'/';
        next_token();
        node=create_binop(op,node,parse_factor());
    }

    return node;
}

ASTNode* parse_expr(){
    ASTNode* node=parse_term();

    while(current.type==TOKEN_PLUS || current.type==TOKEN_MINUS){
        char op = (current.type==TOKEN_PLUS)?'+':'-';
        next_token();
        node=create_binop(op,node,parse_term());
    }

    return node;
}

ASTNode* parse_statement(){

    if(current.type==TOKEN_IDENTIFIER){
        char name[64];
        strcpy(name,current.text);

        next_token();
        next_token();

        ASTNode* expr=parse_expr();

        next_token();

        return create_assign(name,expr);
    }

    if(current.type==TOKEN_RETURN){
        next_token();

        ASTNode* e=parse_expr();

        next_token();

        return create_return(e);
    }

    return NULL;
}
