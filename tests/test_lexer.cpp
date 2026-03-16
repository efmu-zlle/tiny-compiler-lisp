#include "compiler.h"
#include <gtest/gtest.h>

TEST(LexerTest, BasicExpression) {
  string_t input = (string_t) "(add 2 (subtract 4 2))";
  Lexer lexer = tokenize(input);

  TokenType expectedTypes[] = {
      TOKEN_LPAREN,     // (
      TOKEN_NAME,       // add
      TOKEN_INTEGER,    // 2
      TOKEN_LPAREN,     // (
      TOKEN_NAME,       // subtract
      TOKEN_INTEGER,    // 4
      TOKEN_INTEGER,    // 2
      TOKEN_RPAREN,     // )
      TOKEN_RPAREN,     // )
      TOKEN_END_OF_FILE // \0
  };

  ASSERT_EQ(lexer.size, 10) << "Size should be 10";

  for (int i = 0; i < 10; i++) {
    EXPECT_EQ(lexer.tokens[i].type, expectedTypes[i])
        << "Error token at index: " << i;
  }

  free_tokens(&lexer);
}

TEST(LexerTest, BasicStringExpression) {
  string_t input = (string_t) "(concat \"foo\" \"bar\")";
  Lexer lexer = tokenize(input);

  TokenType expectedTypes[] = {
      TOKEN_LPAREN,     // (
      TOKEN_NAME,       // concat
      TOKEN_STRING,     // foo
      TOKEN_STRING,     // bar
      TOKEN_RPAREN,     // )
      TOKEN_END_OF_FILE // \0
  };

  ASSERT_EQ(lexer.size, 6) << "Size should be 6";

  for (int i = 0; i < 6; i++) {
    EXPECT_EQ(lexer.tokens[i].type, expectedTypes[i])
        << "Error token at index: " << i;
  }

  free_tokens(&lexer);
}
