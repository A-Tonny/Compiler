#include "global.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

typedef struct yy_buffer_state* YY_BUFFER_STATE;

extern int yyparse(void);
extern YY_BUFFER_STATE yy_scan_string(const char* str);
extern void yy_delete_buffer(YY_BUFFER_STATE buffer);

int main() {

    char program[4096] = { 0 };
    char line[1024];
    size_t total = 0;

    /* Read entire input until EOF */
    while (fgets(line, sizeof(line), stdin)) {
        size_t len = strlen(line);
        if (total + len >= sizeof(program) - 1)
            break;

        memcpy(program + total, line, len);
        total += len;
    }

    program[total] = '\0';

    YY_BUFFER_STATE buffer = yy_scan_string(program);

    ast_root = NULL;
    semantic_errors = 0;
    syntax_errors = 0;

    enter_scope();

    if (yyparse() == 0 && ast_root != NULL) {

        if (current_lang == LANG_SW)
            printf("=== BLOKI ===\n");
        else
            printf("=== AST ===\n");

        print_ast(ast_root, 0);

        if (current_lang == LANG_SW)
            printf("\n=== Matokeo ya Programu ===\n");
        else
            printf("\n=== Program Output ===\n");

        int ret_flag = 0;
        int ret_value = 0;

        exec_statements(ast_root, &ret_flag, &ret_value);
    }
    else {
        if (current_lang == LANG_SW)
            printf("Ufasiri umeshindikana. Makosa ya sintaksia: %d\n", syntax_errors);
        else
            printf("Parsing failed. %d syntax error(s).\n", syntax_errors);
    }

    exit_scope();
    yy_delete_buffer(buffer);

    return 0;
}