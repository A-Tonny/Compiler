#include "global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ================= AST ================= */

ASTNode* new_node(NodeType type) {
    ASTNode* n = (ASTNode*)malloc(sizeof(ASTNode));
    memset(n, 0, sizeof(ASTNode));
    n->type = type;
    return n;
}

ASTNode* make_const(double val) {
    ASTNode* n = new_node(NODE_NUM);
    n->value = val;
    return n;
}

/* ================= Symbol Table (Stub) ================= */

#define MAX_VARS 100

typedef struct {
    char name[32];
    double value;
    VarType type;
} Variable;

Variable symbol_table[MAX_VARS];
int var_count = 0;

void insert(char* name, int value, VarType type) {
    if (var_count >= MAX_VARS) return;

    strcpy(symbol_table[var_count].name, name);
    symbol_table[var_count].value = value;
    symbol_table[var_count].type = type;
    var_count++;
}

ASTNode* lookup(char* name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return NULL; // we just confirm existence
        }
    }
    return NULL;
}

double get_variable_value(char* name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            return symbol_table[i].value;
        }
    }
    return 0;
}

void set_variable_value(char* name, double val) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(symbol_table[i].name, name) == 0) {
            symbol_table[i].value = val;
            return;
        }
    }
}

/* ================= Scope ================= */

void enter_scope(void) {}
void exit_scope(void) {}

/* ================= Interpreter ================= */

double eval_expression(ASTNode* n) {

    if (!n) return 0;

    switch (n->type) {

    case NODE_NUM:
        return n->value;

    case NODE_ID:
        return get_variable_value(n->name);

    case NODE_BINOP:
        switch (n->op) {
        case '+': return eval_expression(n->left) + eval_expression(n->right);
        case '-': return eval_expression(n->left) - eval_expression(n->right);
        case '*': return eval_expression(n->left) * eval_expression(n->right);
        case '/': return eval_expression(n->left) / eval_expression(n->right);
        case '>': return eval_expression(n->left) > eval_expression(n->right);
        case '<': return eval_expression(n->left) < eval_expression(n->right);
        }
        break;

    default:
        return 0;
    }

    return 0;
}

int exec_statements(ASTNode* n, int* ret_flag, int* ret_value) {

    while (n && !(*ret_flag)) {

        switch (n->type) {

        case NODE_PRINT:
            if (n->left->type == NODE_STRING) {
                printf("%s\n", n->left->name);
            }
            else {
                double val = eval_expression(n->left);
                printf("%lf\n", val);
            }
            break;

        case NODE_ASSIGN:
        {
            double val = eval_expression(n->left);
            set_variable_value(n->name, val);
            break;
        }

        case NODE_BLOCK:
            exec_statements(n->left, ret_flag, ret_value);
            break;

        case NODE_IF:
        {
            double condition = eval_expression(n->left);

            if (condition) {
                exec_statements(n->right, ret_flag, ret_value);
            }
            else if (n->else_body) {
                exec_statements(n->else_body, ret_flag, ret_value);
            }
            break;
        }
        case NODE_WHILE:
        {
            while (eval_expression(n->left)) {
                exec_statements(n->right, ret_flag, ret_value);
                if (*ret_flag) return 0;
            }
            break;
        }
        case NODE_RETURN:
        {
            *ret_flag = 1;
            *ret_value = (int)eval_expression(n->left);
            return 0;
        }

        default:
            break;
        }

        n = n->next;
    }

    return 0;
}

/* ================= Printing ================= */


void print_ast(ASTNode* n, int indent) {

    if (!n) return;

    for (int i = 0; i < indent; i++)
        printf("  ");

    const char* block_label = (current_lang == LANG_SW) ? "BLOKI" : "BLOCK";
    const char* decl_label = (current_lang == LANG_SW) ? "TANGAZA" : "DECL";
    const char* assign_label = (current_lang == LANG_SW) ? "KABIDHI" : "ASSIGN";
    const char* print_label = (current_lang == LANG_SW) ? "CHAPISHA" : "PRINT";
    const char* num_label = (current_lang == LANG_SW) ? "NAMBA" : "NUM";
    const char* string_label = (current_lang == LANG_SW) ? "KUNDI" : "STRING";
    const char* id_label = (current_lang == LANG_SW) ? "KITAMBULISHO" : "ID";
    const char* binop_label = (current_lang == LANG_SW) ? "OP_BIN" : "BINOP";
    switch (n->type) {

    case NODE_BLOCK:
        printf("%s\n", block_label);
        print_ast(n->left, indent + 1);
        break;

    case NODE_IF:
        printf("IF\n");
        print_ast(n->left, indent + 1);
        print_ast(n->right, indent + 1);
        if (n->else_body)
            print_ast(n->else_body, indent + 1);
        break;
    
    case NODE_WHILE:
        printf("WHILE\n");
        print_ast(n->left, indent + 1);   // condition
        print_ast(n->right, indent + 1);  // body
        break;

    case NODE_RETURN:
        printf("RETURN\n");
        print_ast(n->left, indent + 1);
        break;

    case NODE_DECL:
        printf("%s(%s)\n", decl_label, n->name);
        break;

    case NODE_ASSIGN:
        printf("%s(%s)\n", assign_label, n->name);
        print_ast(n->left, indent + 1);
        break;

    case NODE_PRINT:
        printf("%s\n", print_label);
        print_ast(n->left, indent + 1);
        break;

    case NODE_NUM:
        printf("%s(%lf)\n", num_label, n->value);
        break;

    case NODE_STRING:
        printf("%s(%s)\n", string_label, n->name);
        break;

    case NODE_ID:
        printf("%s(%s)\n", id_label, n->name);
        break;

    case NODE_BINOP:
        printf("%s(%c)\n", binop_label, n->op);
        print_ast(n->left, indent + 1);
        print_ast(n->right, indent + 1);
        break;

    default:
        printf("NODE(type=%d)\n", n->type);
    }

    print_ast(n->next, indent);
}

/* ================= Error Handling ================= */

void syntax_error_statement() {
    printf("Syntax error in statement\n");
}

void syntax_error_block() {
    printf("Syntax error in block\n");
}

void log_syntax_error(const char* msg) {
    fprintf(stderr, "%s\n", msg);   // send to stderr instead of stdout
}