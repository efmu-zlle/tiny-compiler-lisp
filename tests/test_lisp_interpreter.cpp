#include "compiler.h"
#include <gtest/gtest.h>

TEST(LispInterpreter, SimpleAdditionExpression) {
    string_t input = (string_t)"(add 10 4)";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    LispObject result = eval_lisp(lisp_root);

    EXPECT_EQ(result.as.v_number, 14); 
    EXPECT_EQ(result.type, LISP_OBJ_INTEGER);

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

TEST(LispInterpreter, SimpleSubtractionExpression) {
    string_t input = (string_t)"(subtract 10 4 3 16)";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    EXPECT_EQ(eval_lisp(lisp_root).as.v_number, -13); 

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

TEST(LispInterpreter, MutipleArgumentsExpression) {
    string_t input = (string_t)"(add 8 (subtract 10 3 2))";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    EXPECT_EQ(eval_lisp(lisp_root).as.v_number, 13);

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

TEST(LispInterpreter, NestedExpression) {
    string_t input = (string_t)"(add 5 (subtract 10 (division 16 4)))";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    EXPECT_EQ(eval_lisp(lisp_root).as.v_number, 11); 

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

TEST(LispInterpreter, PrintStringExpression) {
    string_t input = (string_t)"(print \"hello world\")";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    testing::internal::CaptureStdout();
    
    LispObject result = eval_lisp(lisp_root); 
    
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "hello world\n");
    EXPECT_EQ(result.type, LISP_OBJ_VOID);

    free_lisp_ast(&lisp_root);

    free_tokens(&lexer);
}

TEST(LispInterpreter, PrintMultipleNestedExpression) {
    string_t input = (string_t)"(print \"result is: \" (add 10 (subtract 20 5 2) (multiplication 2 2 2) (division 100 2 5 2)))";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    testing::internal::CaptureStdout();
    
    LispObject result = eval_lisp(lisp_root); 
    
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "result is: 36\n");

    /* free lisp memory */
    free_lisp_ast(&lisp_root);

    /* free tokens */
    free_tokens(&lexer);
}

