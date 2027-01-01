#ifndef LEXER_H
#define LEXER_H

#include "hstrview.h"
#include "hvector.h"
#include <stdbool.h>
enum tokens {
    TOKEN_IDENTIFIER, // 
    TOKEN_COMMA,      // ,
    TOKEN_NUMBER,     // immediate number
    TOKEN_COLON,      // :
    TOKEN_DOT,        // .
};

struct token {
    struct strview view;
    enum tokens token_type;
};

enum lexer_exit_codes {
    LEXER_SUCCESS,
    LEXER_FAILED_AT_TOKENIZING,
};

struct lexer_context {
    struct strview view;
    struct vector *tokens; // element type: struct token
    enum lexer_exit_codes exit_code;
};

struct lexer_context lexer_context_init(const char *const file, uint32_t file_len);
void lexer_context_deinit(struct lexer_context *context);
void lexer_tokenize(struct lexer_context *const context);

struct token token_init(struct strview view, enum tokens token_type);


// helpers
void lexer_print_tokens(const struct vector *const tokens);
#endif
