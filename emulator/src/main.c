#include "emulator.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if(argc != 2) {
        printf("[ERR] Arguments must contain an input binary file path\n");
        return 1;
    }
    char *file_path = argv[1];
    FILE *file = fopen(file_path, "rb");
    if(!file) {
        printf("[ERR] failed to open file: %s\n", file_path);
        return 1;
    }

    if(fseek(file, 0, SEEK_END) != 0) {
        printf("[ERR] (fseek err)\n");
        fclose(file);
        return 1;
    }

    long raw_file_size = ftell(file);
    if(-1 == raw_file_size) {
        printf("[ERR] (ftell err)\n");
        fclose(file);
        return 1;
    }
    uint32_t file_size = (uint32_t) raw_file_size;
    rewind(file);

    uint8_t *program = calloc(file_size, sizeof(uint8_t));
    fread(program, sizeof(program[0]), file_size, file);

    printf("[INFO] program size (in bytes): %d\n", file_size);

    struct emulator *emulator = emulator_new();
    emulator_init(emulator);

    mem_inject(emulator->cpu, CPU_BOOT_ADDR, program, file_size);

    while(!emulator->is_stopped) {
        emulator_next_step(emulator);
    }

    printf("\nCPU INFO\n");
    cpu_print_info(emulator->cpu);

    emulator_delete(emulator);

    free(program);
    fclose(file);
    return 0;
}
