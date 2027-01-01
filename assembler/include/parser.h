#ifndef PARSER_H
#define PARSER_H

#include "hstrview.h"
#include "hvector.h"
#include "instructions.h"
#include <stdint.h>

enum operand_types {
    OP_TYPE_IMMEDIATE8,
    OP_TYPE_REGISTER,
    OP_TYPE_REGISTER_PAIR,
    OP_TYPE_IMMEDIATE16,
    OP_TYPE_COUNT,
};

struct operand {
    union {
        struct token *op;
        struct {
            struct token *op0;
            struct token *op1;
        } pair;
    };
    enum operand_types type;
};
struct node {
    struct operand op0, op1; // dest, src1, src2
    struct node *next_node;
    enum instructions instruction_type;
};

struct parser_label {
    struct strview view;
    uint32_t pc;
};
struct parser_context {
    struct node *main_node;
    struct node *last_node;
    struct vector *labels; // element type: struct parser_label
    struct vector *created_strs; // element type: char *
};

struct parser_context parser_create_context();
struct node *parser_create_node(enum instructions instruction_type, struct operand op0, struct operand op1);
struct operand parser_create_operand(enum operand_types type);

void parser_create_ast(struct parser_context *context, struct vector *tokens);

void parser_add_node_to_ast(struct parser_context *context, struct node *node);

void parser_delete_ast(struct node *main_node);
void parser_delete_node(struct node *node);
void parser_delete_context(struct parser_context *context);


struct vector *bin_writer_ast_to_bin(struct node *main_node);
#endif
