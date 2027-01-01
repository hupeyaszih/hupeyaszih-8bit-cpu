#include "hvector.h"
#include "lexer.h"
#include "parser.h"
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    uint8_t exit_code = 0;

    if(argc != 3) {
        printf("[ERR] Arguments must contain an input file path and an output file path\n");
        exit_code = 1;
        goto exit_0;
    }
    char *input_file_path = argv[1];
    char *output_file_path = argv[2];
    printf("[INFO] Given input file path: %s\n", input_file_path);

    FILE *file = fopen(input_file_path, "r");
    if(!file) {
        printf("[ERR] failed to open file: %s\n", input_file_path);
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

    struct lexer_context lexer_context = lexer_context_init(content, file_size);

    lexer_tokenize(&lexer_context);

    // lexer_print_tokens(lexer_context.tokens);

    struct parser_context parser_context = parser_create_context();
    parser_create_ast(&parser_context, lexer_context.tokens);

    struct vector *bin_bytes = bin_writer_ast_to_bin(parser_context.main_node);

    lexer_context_deinit(&lexer_context);
    parser_delete_ast(parser_context.main_node);

    FILE *out_file = fopen(output_file_path, "w");
    if(!out_file) {
        printf("[ERR] failed to create file: %s\n", output_file_path);
        exit_code = 1;
        goto exit_3;
    }
    for(uint32_t i = 0;i < bin_bytes->count; ++i) {
        uint8_t byte = *(uint8_t *)vector_get(bin_bytes, i);

        fwrite(&byte, 1, 1, out_file);
    }

    if(exit_code == 0) {
        printf("[INFO] finished successfully\n");
    }else {
        printf("[INFO] finished with the exit code: %d\n", exit_code);
    }
exit_3:
    fclose(out_file);

    vector_free(&bin_bytes);
exit_2:
    free(content);
exit_1:
    fclose(file);
exit_0:
    return 0;
}
