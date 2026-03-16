#include <gtest/gtest.h>
#include "compiler.h"

TEST(CodeGeneratorTest, GenerateSimpleCall) {
    string_t input = (string_t)"(add 2 4)";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    CAstNode* c_root = transform(lisp_root);

    string_t code = code_generator(c_root);

    EXPECT_STREQ(code, "add(2, 4);");

    free(code);

    /* free ast memory */
    free_c_ast(&c_root);

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

TEST(CodeGeneratorTest, GenerateNestedCall) {
    string_t input = (string_t)"(add 2 (subtraction 4 2))";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    CAstNode* c_root = transform(lisp_root);

    string_t code = code_generator(c_root);

    EXPECT_STREQ(code, "add(2, subtraction(4, 2));");

    free(code);

    /* free ast memory */
    free_c_ast(&c_root);

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}
