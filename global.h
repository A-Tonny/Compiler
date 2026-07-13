#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdio.h>

/* Language selection */
typedef enum {
    LANG_EN,
    LANG_SW
} Language;

/* AST node types */
typedef enum {
    NODE_PROGRAM,
    NODE_DECL,
    NODE_ASSIGN,
    NODE_BINOP,
    NODE_NUM,
    NODE_ID,
    NODE_RETURN,
    NODE_IF,
    NODE_WHILE,
    NODE_BLOCK,
    NODE_STRING,
    NODE_PRINT
} NodeType;

/* Variable types */
typedef enum {
    TYPE_INT,
    TYPE_BOOL
} VarType;

/* Current language */
extern Language current_lang;

/* AST node structure */
typedef struct ASTNode {
    NodeType type;
    char name[32];
    double value;
    char op;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* next;
    struct ASTNode* else_body;
} ASTNode;

/* Function declarations visible to parser and lexer */
ASTNode* new_node(NodeType type);
ASTNode* make_const(double val);
void insert(char* name, int value, VarType type);
ASTNode* lookup(char* name);

/* Parser / AST globals */
extern ASTNode* ast_root;
extern int semantic_errors;
extern int syntax_errors;

/* Parser / interpreter functions */
extern int yyparse(void);
extern double eval_expression(ASTNode* n);
extern int exec_statements(ASTNode* n, int* ret_flag, int* ret_value);
extern void enter_scope(void);
extern void exit_scope(void);
extern void print_ast(ASTNode* n, int indent);

#endif /* GLOBAL_H */