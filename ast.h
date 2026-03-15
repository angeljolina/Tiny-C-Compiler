#ifndef AST_H
#define AST_H

typedef enum {
    AST_NUMBER,
    AST_VAR,
    AST_BINOP,
    AST_ASSIGN,
    AST_RETURN
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;

    int value;
    char name[64];

    char op;

    struct ASTNode *left;
    struct ASTNode *right;

} ASTNode;

ASTNode* create_number(int value);
ASTNode* create_var(char *name);
ASTNode* create_binop(char op, ASTNode* l, ASTNode* r);
ASTNode* create_assign(char *name, ASTNode* expr);
ASTNode* create_return(ASTNode* expr);

#endif
