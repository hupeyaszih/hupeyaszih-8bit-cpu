#include "parser.h"
#include "hstrview.h"
#include "hvector.h"
#include "instructions.h"
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>

struct parser_context parser_create_context() {
    struct parser_context context;
    context.main_node = NULL;
    context.last_node = NULL;

    context.labels = vector_create(64, sizeof(struct parser_label));
    context.created_strs = vector_create(64, sizeof(char *));
    return context;
}
struct node *parser_create_node(enum instructions instruction_type, struct operand op0, struct operand op1) {
    struct node *node = calloc(1, sizeof(struct node));

    node->instruction_type = instruction_type;
    node->op0 = op0;
    node->op1 = op1;
    node->next_node = NULL;

    return node;
}
struct operand parser_create_operand(enum operand_types type) {
    struct operand operand;
    operand.type = type;

    return operand;
}

void parser_add_node_to_ast(struct parser_context *context, struct node *node) {
    if(!context || !node) return;
    if(NULL == context->main_node) {
        context->main_node = node;
        context->last_node = node;
    }else {
        context->last_node->next_node = node;
        context->last_node = node;
    }
}

static inline struct token *eat(const struct vector *const tokens, uint32_t *cursor, enum tokens expected_token_type) {
    if(*cursor >= tokens->count) {
        return NULL;
    }
    struct token *token = (struct token *) vector_get(tokens, *cursor);
    if(expected_token_type != token->token_type) {
        printf("[ERR(parser:eat)] unexpected token type (expected-unexpected): %d-%d\n", expected_token_type, token->token_type);
        return NULL;
    }
    ++(*cursor);
    return token;
}
void parser_create_ast(struct parser_context *context, struct vector *tokens) {
    if(!context || !tokens) return;

    bool err = false;
    uint32_t pc = 0;
    for (uint32_t cursor = 0; cursor < tokens->count;) {
        struct token *token = (struct token *) vector_get(tokens, cursor);
        ++cursor;

        enum tokens token_type = token->token_type;

        if(token_type != TOKEN_DOT) {
            enum instructions instr_type = instructions_get_instruction_type_by_strview(&token->view);
            if(instr_type == INSTRUCTION_COUNT) continue;
            pc += instructions_get_size_of_encoding_type(instructions_get_encoding_type(instr_type));
            continue;
        }
        struct token *label_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
        eat(tokens, &cursor, TOKEN_COLON);

        struct parser_label label;
        label.view = label_tok->view;
        label.pc   = pc;

        vector_push(context->labels, &label);
    }

    for (uint32_t cursor = 0; cursor < tokens->count;) {
        struct token *token = (struct token *) vector_get(tokens, cursor);
        ++cursor;

        enum tokens token_type = token->token_type;

        if(token_type == TOKEN_DOT) {
            eat(tokens, &cursor, TOKEN_IDENTIFIER);
            eat(tokens, &cursor, TOKEN_COLON);
            continue;
        }

        if(token_type != TOKEN_IDENTIFIER) {
            printf("[ERR(parser)] unexpected token: ");
            strview_print(&token->view);
            printf("\n");
            err = true;
            continue;
        }

        enum instructions instr_type = instructions_get_instruction_type_by_strview(&token->view);
        if(INSTRUCTION_COUNT == instr_type) {
            printf("[ERR(parser)] unexpected token: ");
            printf("%d, ",token->token_type);
            strview_print(&token->view);
            printf("\n");
            err = true;
            continue;
        }

        struct operand op0, op1;
        switch (instr_type) {
            case INSTRUCTIONS_MOV:
            case INSTRUCTIONS_ADD: 
            case INSTRUCTIONS_SUB: 
            case INSTRUCTIONS_DIVS:
            case INSTRUCTIONS_DIVU:
            case INSTRUCTIONS_MULS:
            case INSTRUCTIONS_MULU:
            case INSTRUCTIONS_SHL: 
            case INSTRUCTIONS_SHRS:
            case INSTRUCTIONS_SHRU:
            case INSTRUCTIONS_AND: 
            case INSTRUCTIONS_OR:  
            case INSTRUCTIONS_XOR: 
            case INSTRUCTIONS_SLTS:
            case INSTRUCTIONS_SLTU:
                {
                    struct token *dest_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *src_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_REGISTER);

                    op0.op = dest_tok;
                    op1.op = src_tok;
                    break;
                }
            case INSTRUCTIONS_NOT: 
            case INSTRUCTIONS_NEG: 
            case INSTRUCTIONS_PUSH:
            case INSTRUCTIONS_POP: 
                {
                    struct token *dest_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_COUNT);
                    op0.op = dest_tok;
                    break;
                }
            case INSTRUCTIONS_LDM: 
                {
                    struct token *op0_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok = eat(tokens, &cursor, TOKEN_NUMBER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_IMMEDIATE16);

                    op0.op = op0_tok;
                    op1.op = op1_tok;
                    break;
                }
            case INSTRUCTIONS_STM: 
                {
                    struct token *op0_tok = eat(tokens, &cursor, TOKEN_NUMBER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_IMMEDIATE16);

                    op0.op = op1_tok;
                    op1.op = op0_tok;
                    break;
                }
            case INSTRUCTIONS_LDI:
                {
                    struct token *dest_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *src_tok = eat(tokens, &cursor, TOKEN_NUMBER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_IMMEDIATE8);

                    op0.op = dest_tok;
                    op1.op = src_tok;
                    break;
                }
            case INSTRUCTIONS_LDII: 
                {
                    struct token *op0_tok_0 = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op0_tok_1 = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);

                    struct token *op1_tok_1 = (struct token *) vector_get(tokens, cursor);
                    ++cursor;
                    if(token->token_type != TOKEN_NUMBER && token_type != TOKEN_IDENTIFIER) {
                        printf("[ERR(parser:ldii)] unexpected token type for ldii\n");
                    }

                    if(token_type == TOKEN_IDENTIFIER) {
                        const size_t max_size = 16;
                        for(uint32_t i = 0;i < context->labels->count; ++i) {
                            struct parser_label *label = (struct parser_label *) vector_get(context->labels, i);
                            if(!strview_is_equal(&label->view, &op1_tok_1->view)) continue;

                            char *str = calloc(max_size, sizeof(char));
                            int written = snprintf(str, max_size, "%d", label->pc);
                            if(written < 0 || (size_t) written >= max_size) {
                                printf("[ERR(PARSER-LDII-label)]");
                                free(str);
                                continue;
                            }
                            vector_push(context->created_strs, &str);

                            op1_tok_1->view = strview_create(str, 0, written);
                        }
                    }

                    op0 = parser_create_operand(OP_TYPE_REGISTER_PAIR);
                    op1 = parser_create_operand(OP_TYPE_IMMEDIATE16);

                    op0.pair.op0 = op0_tok_0;
                    op0.pair.op1 = op0_tok_1;
                    op1.op = op1_tok_1;
                    break;
                }
            case INSTRUCTIONS_LDX: 
                {
                    struct token *op0_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok_0 = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok_1 = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_REGISTER_PAIR);

                    op0.op = op0_tok;
                    op1.pair.op0 = op1_tok_0;
                    op1.pair.op1 = op1_tok_1;
                    break;
                }
            case INSTRUCTIONS_STX: 
                {
                    struct token *op1_tok_0 = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok_1 = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op0_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER);
                    op1 = parser_create_operand(OP_TYPE_REGISTER_PAIR);

                    op0.op = op0_tok;
                    op1.pair.op0 = op1_tok_0;
                    op1.pair.op1 = op1_tok_1;
                    break;
                }
            case INSTRUCTIONS_BRZ: 
            case INSTRUCTIONS_BRNZ:
                {
                    struct token *op0_0_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op0_1_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op1_tok   = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER_PAIR);
                    op1 = parser_create_operand(OP_TYPE_REGISTER);

                    op0.pair.op0 = op0_0_tok;
                    op0.pair.op1 = op0_1_tok;
                    op1.op = op1_tok;
                    break;
                }
            case INSTRUCTIONS_JUMP:
            case INSTRUCTIONS_CALL:
                {
                    struct token *op0_0_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);
                    eat(tokens, &cursor, TOKEN_COMMA);
                    struct token *op0_1_tok = eat(tokens, &cursor, TOKEN_IDENTIFIER);

                    op0 = parser_create_operand(OP_TYPE_REGISTER_PAIR);
                    op1 = parser_create_operand(OP_TYPE_COUNT);

                    op0.pair.op0 = op0_0_tok;
                    op0.pair.op1 = op0_1_tok;

                    break;
                }
            case INSTRUCTIONS_RET: 
                {
                    op0 = parser_create_operand(OP_TYPE_COUNT);
                    op1 = parser_create_operand(OP_TYPE_COUNT);
                    break;
                }
            default: 
                {
                    op0 = parser_create_operand(OP_TYPE_COUNT);
                    op1 = parser_create_operand(OP_TYPE_COUNT);
                    break;
                }
        }
        struct node *node = parser_create_node(instr_type, op0, op1);
        parser_add_node_to_ast(context, node);
    }

}

void parser_delete_ast(struct node *main_node) {
    if(!main_node) return;
    struct node *curr = main_node;

    while(curr) {
        struct node *next = curr->next_node;
        parser_delete_node(curr);
        curr = next;
    }
}
void parser_delete_node(struct node *node) {
    if(!node) return;

    free(node);
}

void parser_delete_context(struct parser_context *context) {
    if(!context) return;

    parser_delete_ast(context->main_node);
    for(size_t i = 0;i < context->created_strs->count; ++i) {
        char *str = *(char **) vector_get(context->created_strs, i);
        free(str);
    }
    vector_free(&context->created_strs);
    vector_free(&context->labels);
}
