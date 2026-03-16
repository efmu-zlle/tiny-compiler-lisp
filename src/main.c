#include "compiler.h"

void assert(uint8_t condition, char* message) {
    if (!condition) {
        printf("%s\n", message);
        exit(1);
    }
}

int32_t main(int32_t argc, char* argv[]) {
    /* NOTE: the literal lives in .rodata */
    string_t input = "(print \"the result is: \" (add 5 2 (subtract 10 24 (division 16 4))))";
    // string_t input = "(add 5 2)";

    /* 1. Parser */
    Lexer lexer = tokenize(input);
    /* print_tokens(lexer); */

    LispAstNode* ast = parse(&lexer);

    /* 2. Transformation */
    CAstNode* new_ast = transform(ast);

    /* 3. Code Generator */
    string_t code = code_generator(new_ast);
    printf("%s\n", code);

    /* evaluate */
    eval_lisp(ast);

    /* generate lc3 assembly */
    // lc3_assembly(ast);  /*NOTE: Only works for (add 5 2)*/

    free(code);

    /* free ast memory */
    free_c_ast(&new_ast);

    /* free lisp memory */
    free_lisp_ast(&ast);

    /* free tokens */
    free_tokens(&lexer);
    
    return EXIT_SUCCESS;
}
