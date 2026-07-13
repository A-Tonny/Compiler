%start program
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "global.h"

extern int yylineno;
extern char *yytext;
extern int yylex();
extern int yyparse();
extern FILE *yyin;

int semantic_errors = 0;
int syntax_errors = 0;
void yyerror(const char *s);
void log_syntax_error(const char* msg);

typedef struct ASTNode ASTNode;
void print_ast(ASTNode *n, int indent);
void syntax_error_statement();
void syntax_error_block();

ASTNode* ast_root = NULL;
Language current_lang = LANG_EN;

/* AST and symbol table structs omitted for brevity (same as before) */
%}

/* union and tokens */
%union {
    int ivalue; 
    double dvalue;
    char name[32];
    ASTNode *node;
}

/* Tokens - only canonical English tokens remain */
%token MAIN KAZI_KUU
%token INT NAMBARI
%token BOOL BOOLI
%token TRUE FALSE KWELI UONGO
%token IF ELSE KAMA VINGINEVYO
%token WHILE WAKATI
%token RETURN RUDISHA
%token PRINT CHAPISHA
%token AND OR NOT NA AU SI
%token PLUS MINUS MULT DIV ONGEZA TOA ZIDISHA GAWA
%token ASSIGN KABIDHI
%token GT LT GE LE EQ NE ZAIDI NDOGO_KULIKO ZAIDI_SAWA NDOGO_SAWA SAWA SI_SAWA
%token SEMICOLON LPAREN RPAREN LBRACE RBRACE
%token <dvalue> NUMBER
%token <name> IDENTIFIER STRING

/* Operator precedence (same as before) */
%left OR
%left AND
%right NOT
%left GT LT GE LE EQ NE
%left PLUS MINUS
%left MULT DIV
%right ASSIGN
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%type <node> program function compound_stmt stmt stmt_list
%type <node> declaration assignment return_stmt
%type <node> expression bool_expression rel_expression additive_expression term factor
%type <node> while_stmt
%type <node> matched_stmt unmatched_stmt
%%

program
    : function { ast_root = $1; $$ = $1; }
    ;
type
    : INT
    | BOOL
    | NAMBARI  /* Kiswahili 'nambari' */
    | BOOLI    /* Kiswahili 'booli' */
    ;

function
    : type MAIN LPAREN RPAREN compound_stmt {
        current_lang = LANG_EN;
        $$ = $5;
      }

    | type KAZI_KUU LPAREN RPAREN compound_stmt {
        current_lang = LANG_SW;
        $$ = $5;
      }
    ;
compound_stmt
    : LBRACE stmt_list RBRACE {
        ASTNode *b = new_node(NODE_BLOCK);
        b->left = $2;
        $$ = b;
      }
    ;

stmt_list
    : /* empty */ { $$ = NULL; }
    | stmt_list stmt {
        if ($1 == NULL) {
            $$ = $2;
        } else {
            ASTNode *t = $1;
            while (t->next) t = t->next;
            t->next = $2;
            $$ = $1;
        }
      }
    ;

stmt
    : matched_stmt
    | unmatched_stmt
    ;
matched_stmt
    : declaration
    | assignment
    | return_stmt
    | while_stmt
    | compound_stmt
    | PRINT LPAREN expression RPAREN SEMICOLON {
        ASTNode *n = new_node(NODE_PRINT);
        n->left = $3;
        $$ = n;
      }
    | IF LPAREN expression RPAREN matched_stmt ELSE matched_stmt {
        ASTNode *n = new_node(NODE_IF);
        n->left  = $<node>3;
        n->right = $<node>5;
        n->else_body = $<node>7;
        $$ = n;
      }
unmatched_stmt
    : IF LPAREN expression RPAREN matched_stmt %prec LOWER_THAN_ELSE {
        ASTNode *n = new_node(NODE_IF);
        n->left = $3;
        n->right = $5;
        $$ = n;
      }
    | IF LPAREN expression RPAREN matched_stmt ELSE unmatched_stmt {
        ASTNode *n = new_node(NODE_IF);
        n->left  = $3;
        n->right = $5;
        n->else_body = $<node>7;     /* ← explicit tag here */
        $$ = n;
      }
    ;
declaration
    : type IDENTIFIER SEMICOLON {
        insert($2, 0, TYPE_INT);  /* you may adjust type logic later */
        $$ = new_node(NODE_DECL);
        strncpy($$->name, $2, 31);
      }
    | type IDENTIFIER error {
        syntax_error_statement();
        yyerrok;
        $$ = NULL;
      }
    ;

assignment
    : IDENTIFIER ASSIGN expression SEMICOLON {
        lookup($1);
        ASTNode *n = new_node(NODE_ASSIGN);
        strncpy(n->name, $1, 31);
        n->left = $3;
        $$ = n;
      }
    ;

return_stmt
    : RETURN expression SEMICOLON { ASTNode *n = new_node(NODE_RETURN); n->left = $2; $$ = n; }
    ;

expression : bool_expression { $$ = $1; } ;

bool_expression
    : rel_expression
    | bool_expression AND rel_expression { $$ = new_node(NODE_BINOP); $$->op = 'A'; $$->left = $1; $$->right = $3; }
    | bool_expression OR  rel_expression { $$ = new_node(NODE_BINOP); $$->op = 'O'; $$->left = $1; $$->right = $3; }
    | NOT bool_expression { $$ = new_node(NODE_BINOP); $$->op = '!'; $$->left = $2; }
    ;

rel_expression
    : additive_expression
    | rel_expression GT additive_expression { $$ = new_node(NODE_BINOP); $$->op = '>'; $$->left = $1; $$->right = $3; }
    | rel_expression LT additive_expression { $$ = new_node(NODE_BINOP); $$->op = '<'; $$->left = $1; $$->right = $3; }
    ;

additive_expression
    : term
    | additive_expression PLUS term { $$ = new_node(NODE_BINOP); $$->op = '+'; $$->left = $1; $$->right = $3; }
    | additive_expression MINUS term { $$ = new_node(NODE_BINOP); $$->op = '-'; $$->left = $1; $$->right = $3; }
    ;

term
    : factor
    | term MULT factor { $$ = new_node(NODE_BINOP); $$->op = '*'; $$->left = $1; $$->right = $3; }
    | term DIV factor { $$ = new_node(NODE_BINOP); $$->op = '/'; $$->left = $1; $$->right = $3; }
    ;

factor
    : NUMBER { ASTNode *n = new_node(NODE_NUM); n->value = $1; $$ = n; }
    | IDENTIFIER { lookup($1); $$ = new_node(NODE_ID); strncpy($$->name, $1, 31); }
    | TRUE { $$ = make_const(1); }
    | FALSE { $$ = make_const(0); }
    | LPAREN expression RPAREN { $$ = $2; }
    | STRING { ASTNode *n = new_node(NODE_STRING); strncpy(n->name, $1, 31); $$ = n; }
    ;

while_stmt
    : WHILE LPAREN expression RPAREN stmt {
        ASTNode *n = new_node(NODE_WHILE);
        n->left = $3; n->right = $5; $$ = n;
      }
    ;

%%

void yyerror(const char *s) {
    char buf[128];
    snprintf(buf, sizeof(buf), "Syntax error near '%s'", yytext);
    fprintf(stderr, "%s\n", buf);   // <-- send to stderr
    syntax_errors++;
}