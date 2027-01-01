#include "lexer.h"
#include "hstrview.h"
#include "hvector.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>

struct lexer_context lexer_context_init(const char *const file, uint32_t file_len) {
    struct lexer_context context;
    context.view = strview_create(file, 0, file_len);
    context.tokens = vector_create(512, sizeof(struct token));
    context.exit_code = LEXER_SUCCESS;

    return context;
}

void lexer_context_deinit(struct lexer_context *context) {
    if(!context) return;

    vector_free(&context->tokens);
}

static bool is_comment_slash(const char *ch) {
    if(*ch == '/' && *(ch+1) == '/') {
        return true;
    }
    return false;
}

bool isidentifier(char ch) {
    if(isalnum(ch)) return true;

    switch (ch) {
        case '_': return true;
        default: return false;
    }
    return false;
}

void lexer_tokenize(struct lexer_context *const context) {
    if(!context) return;

    struct strview file = context->view;
    struct vector *tokens = context->tokens;

    for (uint32_t i = 0; i < file.len; ++i) {
        const char *ch = file.str + i;
        bool is_comment = is_comment_slash(ch);
        while (is_comment) {
            ++i;
            ++ch;
            if(is_comment_slash(ch)) break;
        }

        if(isalpha(*ch)) {
            uint32_t start = i;
            while (isidentifier(*ch)) {
                ++ch;
                ++i;
            }
            uint32_t len = i - start;
            struct strview identifier_view = strview_create(file.str, start, len);

            struct token token = token_init(identifier_view, TOKEN_IDENTIFIER);
            vector_push(tokens, &token);
        }

        if(isdigit(*ch)) {
            uint32_t start = i;
            uint8_t num_type = 0; // 0->decimal, 1->bin, 2->hex
            if(i + 1 < file.len) {
                char h = *(ch + 1);
                if('b' == h) {
                    num_type = 1;
                    i += 2;
                }else if('x' == h) {
                    num_type = 2;
                    i += 2;
                }
            }
            if(num_type != 2) {
                while (isdigit(*ch)) {
                    ++ch;
                    ++i;
                }
            } else {
                while (isxdigit(*ch)) {
                    ++ch;
                    ++i;
                }
            }
            uint32_t len = i - start;
            struct strview digit_view = strview_create(file.str, start, len);

            struct token token = token_init(digit_view, TOKEN_NUMBER);
            vector_push(tokens, &token);
            --i;
        }



        if(*ch == ',') {

            struct strview comma_view = strview_create(file.str, i, 1);

            struct token token = token_init(comma_view, TOKEN_COMMA);
            vector_push(tokens, &token);
        }else if(*ch == ':') {
            struct strview colon_view = strview_create(file.str, i, 1);
            struct token token = token_init(colon_view, TOKEN_COLON);
            vector_push(tokens, &token);
        }else if(*ch == '.') {
            struct strview dot_view = strview_create(file.str, i, 1);
            struct token token = token_init(dot_view, TOKEN_DOT);
            vector_push(tokens, &token);
        }
    }
}


struct token token_init(struct strview view, enum tokens token_type) {
    struct token token;
    token.view = view;
    token.token_type = token_type;

    return token;
}


// helpers

void lexer_print_tokens(const struct vector *const tokens) {
    for(uint32_t i = 0;i < tokens->count; ++i) {
        struct token token = *(struct token *)vector_get(tokens, i);

        printf("token type: %d, token: ", token.token_type);
        strview_print(&token.view);
        printf("\n");
    }
}
