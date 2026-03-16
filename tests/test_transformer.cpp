#include <gtest/gtest.h>
#include "compiler.h"

TEST(TransformerTest, TransformSimpleExpression) {
    string_t input = (string_t)"(add 2 4)";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    CAstNode* c_root = transform(lisp_root);

    ASSERT_EQ(c_root->type, C_NODE_PROGRAM);
    ASSERT_EQ(c_root->as.root.count, 1);

    CAstNode* stmt = c_root->as.root.body[0];
    EXPECT_EQ(stmt->type, C_NODE_EXPRESSION_STATEMENT);

    CAstNode* call = stmt->as.statement.expression;
    EXPECT_EQ(call->type, C_NODE_CALL_EXPRESSION);
    EXPECT_TRUE(string_equal_to(call->as.callee.v_name, (string_t)"add"));

    EXPECT_EQ(call->as.callee.args_count, 2);
    EXPECT_TRUE(string_equal_to(call->as.callee.args[0]->as.v_literal, (string_t)"2"));
    EXPECT_TRUE(string_equal_to(call->as.callee.args[1]->as.v_literal, (string_t)"4"));

    free_c_ast(&c_root);
    free_lisp_ast(&lisp_root);
    free_tokens(&lexer);
}

TEST(TransformerTest, NestedExpression) {
    string_t input = (string_t)"(add 2 (subtract 4 2))";

    Lexer lexer = tokenize(input); 

    LispAstNode* lisp_root = parse(&lexer);

    CAstNode* c_root = transform(lisp_root);

    CAstNode* add_call = c_root->as.root.body[0]->as.statement.expression;
    CAstNode* sub_call = add_call->as.callee.args[1];

    EXPECT_EQ(sub_call->type, C_NODE_CALL_EXPRESSION);
    EXPECT_TRUE(string_equal_to(sub_call->as.callee.v_name, (string_t)"subtract"));
    
    EXPECT_EQ(sub_call->as.callee.args_count, 2);
    EXPECT_TRUE(string_equal_to(sub_call->as.callee.args[0]->as.v_literal, (string_t)"4"));
    EXPECT_TRUE(string_equal_to(sub_call->as.callee.args[1]->as.v_literal, (string_t)"2"));

    free_c_ast(&c_root);
    free_lisp_ast(&lisp_root);
    free_tokens(&lexer);
}
