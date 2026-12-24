#include "emulator.h"
#include "cpu.h"
#include <stdio.h>
#include <stdlib.h>

struct emulator *emulator_new() {
    struct emulator *emulator = calloc(1, sizeof(struct emulator));
    return emulator;
}

void emulator_delete(struct emulator *emulator) {
    cpu_delete(emulator->cpu);
    free(emulator);
}

void emulator_init(struct emulator *const emulator) {
    emulator->is_stopped = false;

    struct cpu *cpu = cpu_new();
    emulator->cpu = cpu;

    printf("Emulator is initialized:\n");
    cpu_print_info(emulator->cpu);
    printf("\n---\n\n");
}


void emulator_next_step(struct emulator *const emulator) {
    cpu_next_step(emulator->cpu);
    printf("next step is executed\n");
}
