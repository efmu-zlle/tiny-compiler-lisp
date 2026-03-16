#include <gtest/gtest.h>
#include "compiler.h"

TEST(ParserTest, ParseBasicExpression) {
    string_t input = (string_t)"(add 2 4)";
    Lexer lexer = tokenize(input); 
    
    LispAstNode* root = parse(&lexer);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->type, LISP_NODE_PROGRAM);

    LispAstNode* add_node = root->params[0];
    ASSERT_NE(add_node, nullptr);
    EXPECT_EQ(add_node->type, LISP_NODE_EXPRESSION);
    EXPECT_TRUE(string_equal_to(add_node->as.v_name, (string_t)"add"));

    LispAstNode* first_param = add_node->params[0];
    ASSERT_NE(first_param, nullptr);
    EXPECT_EQ(first_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(first_param->as.v_literal, (string_t)"2"));

    LispAstNode* second_param = add_node->params[1];
    ASSERT_NE(second_param, nullptr);
    EXPECT_EQ(second_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(second_param->as.v_literal, (string_t)"4"));

    free_lisp_ast(&root);
    free_tokens(&lexer);
}

TEST(ParserTest, ParseNestedExpression) {
    string_t input = (string_t)"(add 2 (subtract 4 2))";
    Lexer lexer = tokenize(input); 
    
    LispAstNode* root = parse(&lexer);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->type, LISP_NODE_PROGRAM);

    LispAstNode* add_node = root->params[0];
    ASSERT_NE(add_node, nullptr);
    EXPECT_EQ(add_node->type, LISP_NODE_EXPRESSION);
    EXPECT_TRUE(string_equal_to(add_node->as.v_name, (string_t)"add"));

    LispAstNode* first_param = add_node->params[0];
    ASSERT_NE(first_param, nullptr);
    EXPECT_EQ(first_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(first_param->as.v_literal, (string_t)"2"));

    LispAstNode* second_param = add_node->params[1];
    ASSERT_NE(second_param, nullptr);
    EXPECT_EQ(second_param->type, LISP_NODE_EXPRESSION);
    EXPECT_TRUE(string_equal_to(second_param->as.v_name, (string_t)"subtract"));

    LispAstNode* inside_first = second_param->params[0];
    ASSERT_NE(inside_first, nullptr);
    EXPECT_EQ(inside_first->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(inside_first->as.v_literal, (string_t)"4"));

    LispAstNode* inside_second = second_param->params[1];
    ASSERT_NE(inside_second, nullptr);
    EXPECT_EQ(inside_second->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(inside_second->as.v_literal, (string_t)"2"));

    free_lisp_ast(&root);
    free_tokens(&lexer);
}

TEST(ParserTest, ParseThreeParameters) {
    string_t input = (string_t)"(add 4 2 4)";
    Lexer lexer = tokenize(input); 
    
    LispAstNode* root = parse(&lexer);

    ASSERT_NE(root, nullptr);
    EXPECT_EQ(root->type, LISP_NODE_PROGRAM);

    LispAstNode* add_node = root->params[0];
    ASSERT_NE(add_node, nullptr);
    EXPECT_EQ(add_node->type, LISP_NODE_EXPRESSION);
    EXPECT_TRUE(string_equal_to(add_node->as.v_name, (string_t)"add"));

    LispAstNode* first_param = add_node->params[0];
    ASSERT_NE(first_param, nullptr);
    EXPECT_EQ(first_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(first_param->as.v_literal, (string_t)"4"));

    LispAstNode* second_param = add_node->params[1];
    ASSERT_NE(second_param, nullptr);
    EXPECT_EQ(second_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(second_param->as.v_literal, (string_t)"2"));

    LispAstNode* third_param = add_node->params[2];
    ASSERT_NE(third_param, nullptr);
    EXPECT_EQ(third_param->type, LISP_NODE_NUMBER_LITERAL);
    EXPECT_TRUE(string_equal_to(third_param->as.v_literal, (string_t)"4"));

    free_lisp_ast(&root);
    free_tokens(&lexer);
}
