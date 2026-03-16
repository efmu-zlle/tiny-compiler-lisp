#ifndef COMPILER_H
#define COMPILER_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_TOKENS (1 << 6) /* 64 bytes */
#define MAX_PARAMS (1 << 2) /* 4 bytes */
#define MAX_ARGS (1 << 2) /* 4 bytes */
#define BUFFER_BASE_SIZE (1 << 7) /* 128 bytes */

typedef enum {
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_NAME,
    TOKEN_INTEGER,
    TOKEN_STRING,
    TOKEN_END_OF_FILE
} TokenType;

typedef enum {
    LISP_NODE_PROGRAM,
    LISP_NODE_EXPRESSION,
    LISP_NODE_NUMBER_LITERAL,
    LISP_NODE_STRING_LITERAL
} LispNodeType;

typedef enum {
    LISP_ADD,
    LISP_SUBTRACT,
    LISP_MUTIPLICATION,
    LISP_DIVISION,
} LispArithmeticType;

typedef enum {
    C_NODE_PROGRAM,
    C_NODE_EXPRESSION_STATEMENT,
    C_NODE_CALL_EXPRESSION,
    C_NODE_NUMBER_LITERAL,
    C_NODE_STRING_LITERAL
} CNodeType;

typedef enum {
    LISP_OBJ_INTEGER,
    LISP_OBJ_STRING,
    LISP_OBJ_VOID,
} LispObjectType;

typedef char *string_t;

typedef struct {
    string_t base;
    uint64_t size;
} String;

typedef struct {
    TokenType type;
    String v_token;
} Token;

typedef struct {
    /* Token List */
    Token *tokens;

    /* Token List size*/
    uint64_t size;

    /* position of current token with tokens[position]*/
    uint32_t position;

    /* next position of token with tokens[read_position]*/
    uint32_t read_position;

    /* what is the current token based on read_position*/
    Token token;
} Lexer;

typedef struct LispAstNode {
    /* base and size */
    union {
        String v_name;
        String v_literal;
    } as;

    struct LispAstNode* params[MAX_PARAMS];
    uint8_t params_count;

    /* the type */
    LispNodeType type;
} LispAstNode;

typedef struct CAstNode {
    CNodeType type;

    union {
        /* string literal */
        String v_literal;

        struct {
            String v_name;
            /* arguments */
            struct CAstNode* args[MAX_ARGS];
            uint8_t args_count;
        } callee;

        struct {
            struct CAstNode* expression;
        } statement;
        
        struct {
            struct CAstNode* body[MAX_ARGS];
            uint8_t count;
        } root;
    } as;
} CAstNode;

typedef struct {
    string_t data;
    uint64_t size;
    uint64_t capacity;
} StringBuffer;

typedef struct {
    LispArithmeticType type;
    string_t v_option;
} LispArithmetic;

typedef struct {
    LispObjectType type;
    union {
        int32_t v_number;
        String v_string;
    } as;
} LispObject;

/* string functions */
uint8_t string_compare_to(String, String);
uint8_t string_equal_to(String, string_t);
String new_string(string_t, uint64_t);

/* token functions */
Token new_token(String, TokenType);
Token lex_token(string_t, uint16_t*);
Lexer tokenize(string_t);
Token current_token(Lexer*);
Token peek_token(Lexer*);
void advance_token(Lexer*);
void print_tokens(Lexer);
void free_tokens(Lexer*);

/* parse functions */
LispAstNode* lisp_node_create(LispNodeType);
LispAstNode* lisp_node_number(Lexer*);
LispAstNode* lisp_node_string(Lexer*);
LispAstNode* lisp_node_expression(Lexer*);
void match_token(TokenType, Lexer*);
void lisp_push(LispAstNode*, LispAstNode*);
LispAstNode* parse_program(Lexer*);
LispAstNode* parse(Lexer*);
void free_lisp_ast(LispAstNode**);

/* transformer functions */
CAstNode* c_node_create(CNodeType);
CAstNode* c_node_number(String);
CAstNode* c_node_string(String);
CAstNode* c_node_expression(String);
CAstNode* transform_node(LispAstNode*);
CAstNode* transform(LispAstNode*);
void free_c_ast(CAstNode**);

/* code generator */
void append_buffer(StringBuffer*, String);
void generate_recursive(CAstNode*, StringBuffer*);
string_t code_generator(CAstNode*);

/* evaluation */
int32_t arithmetic_option(String);
LispObject eval_lisp(LispAstNode*);

void lc3_assembly_recursive(LispAstNode*, FILE*);
void lc3_assembly(LispAstNode*);

#ifdef __cplusplus
}
#endif

#endif
