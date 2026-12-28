
#include "hstrview.h"
#include "lexer.h"
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    uint8_t exit_code = 0;

    if(argc != 2) {
        printf("[ERR] Arguments must contain a file path\n");
        exit_code = 1;
        goto exit_0;
    }
    char *file_path = argv[1];
    printf("[INFO] Given file path: %s\n", file_path);

    FILE *file = fopen(file_path, "r");
    if(!file) {
        printf("[ERR] failed to open file: %s\n", file_path);
        exit_code = 1;
        goto exit_0;
    }

    if(fseek(file, 0, SEEK_END) != 0) {
        printf("[ERR] (fseek err)\n");
        exit_code = 1;
        goto exit_1;
    }

    uint32_t file_size = ftell(file);
    if(-1 == file_size) {
        printf("[ERR] (ftell err)\n");
        exit_code = 1;
        goto exit_1;
    }
    rewind(file);

    printf("[INFO] the fiven file contains %" PRIu32 " of bytes\n", file_size);


    char *content = calloc(file_size, sizeof(char));
    fread(content, sizeof(*content), file_size, file);

    struct lexer_context context = lexer_context_init(content, file_size);

    lexer_tokenize(&context);

    lexer_print_tokens(context.tokens);

    lexer_context_deinit(&context);
exit_2:
    free(content);
exit_1:
    fclose(file);
exit_0:
    return 0;
}
