#include "compiler.h"

uint8_t string_compare_to(String token, String target) {
    if (token.size != target.size) return 0;
    return memcmp(token.base, target.base, token.size) == 0;
}

uint8_t string_equal_to(String token, string_t target) {
    size_t size = strlen(target);
    if (token.size != size) return 0;
    return memcmp(token.base, target, token.size) == 0;
}

Token new_token(String v_token, TokenType type) {
    return (Token){.v_token = v_token, .type = type};
}

String new_string(string_t base, uint64_t size) {
    return (String){.base = base, .size = size};
}

Token lex_token(string_t input, uint16_t* pc) {
    Token token = {0};
    uint16_t pos = *pc;

    while (input[pos] == ' ') pos++;

    uint16_t start_pos = pos;
    switch (input[pos]) {
        case '(':
            pos++;
            token = new_token(new_string(input + start_pos, 1), TOKEN_LPAREN);
            break;

        case ')':
            pos++;
            token = new_token(new_string(input + start_pos, 1), TOKEN_RPAREN);
            break;

        case '\"': {
            pos++;
            start_pos = pos;
            while (input[pos] != '\"' && input[pos] != '\0') pos++;

            uint64_t size = pos - start_pos;
            token = new_token(new_string(input + start_pos, size), TOKEN_STRING);
            
            if (input[pos] == '\"') pos++;
        } break;

        case '\0':
            token = new_token(new_string(input + start_pos, 1), TOKEN_END_OF_FILE);
            break;

        default: {
            TokenType type = TOKEN_NAME;
            if (input[pos] >= '0' && input[pos] <= '9') type = TOKEN_INTEGER;

            while (input[pos] != '\0' && input[pos] != ' ' && input[pos] != ')') pos++;

            uint64_t size = pos - start_pos;
            token = new_token(new_string(input + start_pos, size), type);
        } break;
    }

    *pc = pos;
    return token;
}

Lexer tokenize(string_t input) {
    Lexer l = {0};
    l.tokens = (Token*)malloc(sizeof(Token) * MAX_TOKENS);

    Token t = {0};
    uint16_t pc = 0;

    do {
        t = lex_token(input, &pc);
        *(l.tokens + l.size) = t;
        l.size++;
    } while(t.type != TOKEN_END_OF_FILE);

    return l;
}

Token current_token(Lexer* lexer) {
    return lexer->token;
}

Token peek_token(Lexer* lexer) {
    if (lexer->read_position >= lexer->size) {
        return lexer->tokens[lexer->size - 1];
    } 
    return lexer->tokens[lexer->read_position];
}

void advance_token(Lexer* lexer) {
    if (lexer->read_position >= lexer->size) {
        lexer->token = lexer->tokens[lexer->size - 1];
    } else {
        lexer->token = lexer->tokens[lexer->read_position];
    }
    lexer->position = lexer->read_position;
    lexer->read_position++;
}

void free_tokens(Lexer* lexer) {
    free(lexer->tokens);
    lexer->tokens = NULL;
}

void print_tokens(Lexer lexer) {
    string_t tok_types[] = {
        "TOKEN_LPAREN",
        "TOKEN_RPAREN",
        "TOKEN_NAME",
        "TOKEN_INTEGER",
        "TOKEN_STRING",
        "TOKEN_END_OF_FILE"
    };

    for (int32_t i = 0; i < lexer.size; i++) {
        uint32_t k = lexer.tokens[i].type;  
        printf(
            "{token: '%.*s', type: %s}\n",
            (int32_t)lexer.tokens[i].v_token.size,
            lexer.tokens[i].v_token.base,
            tok_types[k]
        );
    }
}

LispAstNode* lisp_node_create(LispNodeType type) {
    LispAstNode* new_node = (LispAstNode*)malloc(sizeof(LispAstNode));
    memset(new_node, 0, sizeof(LispAstNode));
    new_node->type = type;
    return new_node;
}

LispAstNode* lisp_node_number(Lexer* lexer) {
    LispAstNode* new_node = lisp_node_create(LISP_NODE_NUMBER_LITERAL);
    new_node->as.v_literal = current_token(lexer).v_token;
    advance_token(lexer);
    return new_node;
}

LispAstNode* lisp_node_string(Lexer* lexer) {
    LispAstNode* new_node = lisp_node_create(LISP_NODE_STRING_LITERAL);
    new_node->as.v_literal = current_token(lexer).v_token;
    advance_token(lexer);
    return new_node;
}

LispAstNode* lisp_node_expression(Lexer* lexer) {
    LispAstNode* new_node = lisp_node_create(LISP_NODE_EXPRESSION);
    new_node->as.v_name = current_token(lexer).v_token;
    advance_token(lexer);
    return new_node;
}

void match_token(TokenType expected, Lexer* lexer) {
    Token t = peek_token(lexer);
    if (t.type != expected) {
        fprintf(stderr, "Syntax Error: Expected %d but got %d\n", expected, t.type);
        exit(EXIT_FAILURE);
    }

    advance_token(lexer);
}

void lisp_push(LispAstNode* parent, LispAstNode* child) {
    if (parent->params_count > MAX_PARAMS) {
        fprintf(stderr, "Params Error: Too many parameters");
        exit(EXIT_FAILURE);
    }
    parent->params[parent->params_count] = child;
    parent->params_count++;
}

LispAstNode* parse_program(Lexer* lexer) {
    if (current_token(lexer).type == TOKEN_INTEGER) {
        return lisp_node_number(lexer);
    }

    if (current_token(lexer).type == TOKEN_STRING) {
        return lisp_node_string(lexer);
    }

    if (current_token(lexer).type == TOKEN_LPAREN) {
        match_token(TOKEN_NAME, lexer);
        
        LispAstNode* parent = lisp_node_expression(lexer);
        while (current_token(lexer).type != TOKEN_RPAREN) {
            LispAstNode* child = parse_program(lexer);
            lisp_push(parent, child);
        }

        advance_token(lexer);
        return parent;
    }

    return NULL;
}

LispAstNode* parse(Lexer* lexer) {
    advance_token(lexer);
    LispAstNode* program_node = lisp_node_create(LISP_NODE_PROGRAM);
    lisp_push(program_node, parse_program(lexer));
    return program_node;
}

void free_lisp_ast(LispAstNode** ast) {
    if (ast == NULL || *ast == NULL) return;

    LispAstNode* current = *ast;

    switch(current->type) {
        /* fallthrough */
        case LISP_NODE_PROGRAM:
        case LISP_NODE_EXPRESSION:
            for (int32_t i = 0; i < current->params_count; i++) {
                if (current->params[i] != NULL) {
                    free_lisp_ast(&current->params[i]);
                }
            }
            break;
        
        /* fallthrough */
        case LISP_NODE_NUMBER_LITERAL:
        case LISP_NODE_STRING_LITERAL:
            break;

        default:
            exit(EXIT_FAILURE);
    }

    free(current);
    *ast = NULL;
}

CAstNode* c_node_create(CNodeType type) {
    CAstNode* new_node = (CAstNode*)malloc(sizeof(CAstNode));
    memset(new_node, 0, sizeof(CAstNode));
    new_node->type = type;
    return new_node;
}

CAstNode* c_node_number(String v_literal) {
    CAstNode* new_node = c_node_create(C_NODE_NUMBER_LITERAL);
    new_node->as.v_literal = v_literal;
    return new_node;
}

CAstNode* c_node_string(String v_literal) {
    CAstNode* new_node = c_node_create(C_NODE_STRING_LITERAL);
    new_node->as.v_literal = v_literal;
    return new_node;
}

CAstNode* c_node_expression(String v_name) {
    CAstNode* new_node = c_node_create(C_NODE_CALL_EXPRESSION);
    new_node->as.callee.v_name = v_name;
    return new_node;
}

CAstNode* transform_node(LispAstNode* lisp_root) {
    if (lisp_root->type == LISP_NODE_NUMBER_LITERAL) {
        return c_node_number(lisp_root->as.v_literal);
    }

    if (lisp_root->type == LISP_NODE_STRING_LITERAL) {
        return c_node_string(lisp_root->as.v_literal);
    }

    if (lisp_root->type == LISP_NODE_EXPRESSION) {
        CAstNode* parent = c_node_expression(lisp_root->as.v_name);
        for (int32_t i = 0; i < lisp_root->params_count; i++) {
            CAstNode* child = transform_node(lisp_root->params[i]);
            parent->as.callee.args[parent->as.callee.args_count++] = child;
        }

        return parent;
    }

    return NULL;
}

CAstNode* transform(LispAstNode* lisp_root) {
    CAstNode* program = c_node_create(C_NODE_PROGRAM);

    if (lisp_root->type == LISP_NODE_PROGRAM) {
        for (int32_t i = 0; i < lisp_root->params_count; i++) {
            CAstNode* expression = transform_node(lisp_root->params[i]);

            CAstNode* stmt = c_node_create(C_NODE_EXPRESSION_STATEMENT);
            stmt->as.statement.expression = expression;
            
            program->as.root.body[program->as.root.count++] = stmt;
        }
    }

    return program;
}

void free_c_ast(CAstNode** root) {
    if (*root == NULL || root == NULL) return;

    CAstNode* current = *root;
    switch (current->type) {
        case C_NODE_PROGRAM:
            for (int32_t i = 0; i < current->as.root.count; i++) {
                free_c_ast(&current->as.root.body[i]);
            }
            break;

        case C_NODE_EXPRESSION_STATEMENT:
            free_c_ast(&current->as.statement.expression);
            break;

        case C_NODE_CALL_EXPRESSION:
            for (int32_t i = 0; i < current->as.callee.args_count; i++) {
                free_c_ast(&current->as.callee.args[i]);
            }
            break;

        case C_NODE_NUMBER_LITERAL:
        case C_NODE_STRING_LITERAL:
            break;

        default: 
            fprintf(stderr, "Unknown node\n");
            exit(EXIT_FAILURE);
    }

    free(current);
    *root = NULL;
}

void append_buffer(StringBuffer* buf, String src) {
    if ((buf->size + src.size + 1) > buf->capacity) {
        uint64_t new_capacity = buf->capacity * 2;

        string_t temp = (string_t)realloc(buf->data, new_capacity);
        if (!temp) {
            return;
        }

        buf->data = temp;
        buf->capacity = new_capacity;
    }

    memcpy(buf->data + buf->size, src.base, src.size);
    buf->size += src.size;
    buf->data[buf->size] = '\0';
}

void generate_recursive(CAstNode* root, StringBuffer* buf) {
    switch (root->type) {
        case C_NODE_NUMBER_LITERAL:
            append_buffer(buf, root->as.v_literal);
            break;
        
        case C_NODE_STRING_LITERAL:
            append_buffer(buf, (String){.base = "\"", .size = 1});
            append_buffer(buf, root->as.v_literal);
            append_buffer(buf, (String){.base = "\"", .size = 1});
            break;
    
        case C_NODE_PROGRAM:
            for (int32_t i = 0; i < root->as.root.count; i++) {
                generate_recursive(root->as.root.body[i], buf);
            }
            break;
        
        case C_NODE_EXPRESSION_STATEMENT:
            generate_recursive(root->as.statement.expression, buf);
            append_buffer(buf, (String){.base = ";", .size = 1});
            break;
        
        case C_NODE_CALL_EXPRESSION:
            append_buffer(buf, root->as.callee.v_name);
            append_buffer(buf, (String){.base = "(", .size = 1});

            for (int32_t i = 0; i < root->as.callee.args_count; i++) {
                generate_recursive(root->as.callee.args[i], buf);

                if (i < root->as.callee.args_count - 1) { /* We don't want to add an extra ", " */
                    append_buffer(buf, (String){.base = ", ", .size = 2});
                }
            }

            append_buffer(buf, (String){.base = ")", .size = 1});
            break;

        default:
            exit(EXIT_FAILURE);
    }
}

string_t code_generator(CAstNode* root) {
    StringBuffer buf = {
        .data = (string_t)malloc(BUFFER_BASE_SIZE),
        .size = 0,
        .capacity = BUFFER_BASE_SIZE
    };

    buf.data[0] = '\0';
    generate_recursive(root, &buf);
    return buf.data;
}

int32_t convert_to_int(String literal) {
    int32_t i = 0, number = 0;

    while (i < literal.size) {
        number = number * 10 + literal.base[i] - '0'; 
        i++;
    }

    return number;
}


int32_t arithmetic_option(String str) {
   LispArithmetic ari[] = {
        LISP_ADD, "add",
        LISP_SUBTRACT, "subtract",
        LISP_MUTIPLICATION, "multiplication",
        LISP_DIVISION, "division",
    };

    for (int i = 0; i < 4; i++) {
        if (string_equal_to(str, ari[i].v_option)) return ari[i].type;
    }

    return -1;
}

LispObject eval_lisp(LispAstNode* root) {
    LispAstNode* current = root;

    switch(current->type) {
        case LISP_NODE_PROGRAM:
            for (int32_t i = 0; i < current->params_count; i++) {
                return eval_lisp(current->params[i]);
            }

        case LISP_NODE_EXPRESSION: {
            if (string_equal_to(current->as.v_name, "print")) {
                for (int32_t i = 0; i < current->params_count; i++) {
                    LispObject arg = eval_lisp(current->params[i]);

                    if (arg.type == LISP_OBJ_STRING) {
                        printf("%.*s", (int32_t)arg.as.v_string.size, arg.as.v_string.base);
                    } else {
                        printf("%d", arg.as.v_number);
                    }
                }

                printf("\n");
                return (LispObject){.type = LISP_OBJ_VOID};
            }

            LispObject curr_val = eval_lisp(current->params[0]);
            int32_t option = arithmetic_option(current->as.v_name);

            if (option == LISP_SUBTRACT && current->params_count == 1) {
                return (LispObject){.type = LISP_OBJ_INTEGER, .as.v_number = -curr_val.as.v_number};
            }

            for (int32_t i = 1; i < current->params_count; i++) {
                LispObject next_val = eval_lisp(current->params[i]);

                switch (option) {
                    case LISP_ADD: curr_val.as.v_number += next_val.as.v_number; break;
                    case LISP_SUBTRACT: curr_val.as.v_number -= next_val.as.v_number; break;
                    case LISP_MUTIPLICATION: curr_val.as.v_number *= next_val.as.v_number; break;
                    case LISP_DIVISION:
                        if (next_val.as.v_number == 0) {
                            exit(EXIT_FAILURE);
                        }

                        curr_val.as.v_number /= next_val.as.v_number;
                        break;
                }
            }

            return curr_val;
        }

        case LISP_NODE_STRING_LITERAL:
            return (LispObject){.type = LISP_OBJ_STRING, .as.v_string = current->as.v_literal};
        
        case LISP_NODE_NUMBER_LITERAL:
            return (LispObject){.type = LISP_OBJ_INTEGER, .as.v_number = convert_to_int(current->as.v_literal)};

        default:
            fprintf(stderr, "Unknown lisp node\n");
            exit(EXIT_FAILURE);

    }
}

void lc3_assembly_recursive(LispAstNode* root, FILE *file) {
    LispAstNode* current = root;

    switch (current->type) {
        case LISP_NODE_PROGRAM:
            fprintf(file, ".ORIG x3000\nAND R0, R0, #0\n");
            for (int32_t i = 0; i < current->params_count; i++) {
                lc3_assembly_recursive(current->params[i], file);
            }
            fprintf(file, "HALT\n.END\n");
            break;

        case LISP_NODE_EXPRESSION:
            for (int32_t i = 0; i < current->params_count; i++) {
                lc3_assembly_recursive(current->params[i], file);
            }
            break;

        case LISP_NODE_NUMBER_LITERAL:
            fprintf(file, "ADD R0, R0, #%.*s\n", (int32_t)current->as.v_literal.size, current->as.v_literal.base);
            break;

        default:
            fprintf(stderr, "Unknown lisp node\n");
            exit(EXIT_FAILURE);
    }
}

void lc3_assembly(LispAstNode* root) {
    FILE *output_file = fopen("output.asm", "w");

    if (output_file == NULL) {
        fprintf(stderr, "Open: failed to open the file\n");
        return;
    }

    lc3_assembly_recursive(root, output_file);

    fclose(output_file);
}
