/*int main() {

    int lang_choice;
    int mode_choice;

    setbuf(stdout, NULL);  

    printf("Choose language / Chagua lugha:\n");
    printf("1. English\n");
    printf("2. Kiswahili\n> ");
    scanf("%d", &lang_choice);

    current_lang = (lang_choice == 2) ? LANG_SW : LANG_EN;

    printf("\n");
    if (current_lang == LANG_EN) {
        printf("Choose mode:\n");
        printf("1. Compile program\n");
        printf("2. Calculator\n> ");
    } else {
        printf("Chagua modi:\n");
        printf("1. Kusanya programu\n");
        printf("2. Kikokotoo\n> ");
    }

    scanf("%d", &mode_choice);
    getchar();   // consume leftover newline

    /* ================= CALCULATOR MODE ================= */
    if (mode_choice == 2) {

        while (1) {

            if (current_lang == LANG_EN)
                printf("\nEnter expression (or q to quit): ");
            else
                printf("\nWeka usemi (au q kuacha): ");

            char input[256];
            fgets(input, sizeof(input), stdin);

            if (input[0] == 'q' || input[0] == 'Q') {
                printf(current_lang == LANG_EN ? "Goodbye!\n"
                                               : "Kwaheri!\n");
                break;
            }

            YY_BUFFER_STATE buffer = yy_scan_string(input);
            ast_root = NULL;

            if (yyparse() == 0 && ast_root != NULL) {
                double value = eval_expression(ast_root);

                if (current_lang == LANG_EN)
                    printf("Result = %.6f\n", value);
                else
                    printf("Jibu = %.6f\n", value);
            }

            yy_delete_buffer(buffer);  // inside while loop
        }
    }

    /* ================= COMPILER MODE ================= */
    printf(current_lang == LANG_EN ?
           "Entering compiler mode...\n" :
           "Inaingia modi ya kusanyaji...\n");

    printf(current_lang == LANG_EN ?
           "Enter your program below.\nPress Ctrl+Z then Enter to finish.\n\n"
           :
           "Andika programu yako hapa chini.\nBonyeza Ctrl+Z kisha Enter kumaliza.\n\n");

    enter_scope();
    semantic_errors = 0;
    syntax_errors = 0;
    int parse_result = yyparse();  // renamed to avoid redeclaration
    if (syntax_error_count > 0) {
    printf("\nSyntax Errors (%d):\n", syntax_error_count);

    for (int i = 0; i < syntax_error_count; i++) {
        printf("Line %d: %s\n",
               syntax_error_list[i].line,
               syntax_error_list[i].message);
    }
}
    printf("\n--- Debug after yyparse ---\n");
printf("yyparse returned: %d\n", parse_result);
   if (parse_result == 0 && ast_root != NULL) {

    if (syntax_errors > 0 || semantic_errors > 0) {

        if (current_lang == LANG_EN) {
            printf("\nCompilation finished with:\n");
            printf("%d syntax error(s)\n", syntax_errors);
            printf("%d semantic error(s)\n", semantic_errors);
        } else {
            printf("\nUjengaji umekamilika na:\n");
            printf("Makosa %d ya sintaksia\n", syntax_errors);
            printf("Makosa %d ya kisemantiki\n", semantic_errors);
        }

    } else {

        printf(current_lang == LANG_EN ?
               "\nAST built successfully:\n" :
               "\nAST imejengwa kwa mafanikio:\n");

        print_ast(ast_root, 0);

        int ret_flag = 0;
        int ret_value = 0;

        printf("\n--- Program Output ---\n");
        exec_statements(ast_root, &ret_flag, &ret_value);
    }

} else {

    if (current_lang == LANG_EN) {
        printf("\nParsing failed.\n");
        printf("%d syntax error(s) detected.\n", syntax_errors);
    } else {
        printf("\nUchanganuzi umeshindikana.\n");
        printf("Makosa %d ya sintaksia yamegunduliwa.\n", syntax_errors);
    }
}

    exit_scope();
    printf("\nPress Enter to exit...");
    getchar();

    return parse_result ? 1 : 0;
}*/