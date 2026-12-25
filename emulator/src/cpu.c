#include "cpu.h"
#include "instructions.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

struct cpu *cpu_new() {
    struct cpu *cpu = calloc(1, sizeof(struct cpu));
    cpu->name = "Hupeyaszih 8-bit CPU";

    cpu->pc = CPU_BOOT_ADDR;
    cpu->rs = CPU_STACK_ADDR;
    cpu->S = CPU_DEFAULT_S_REG;

    for(uint8_t i = 0;i < CPU_GPR_COUNT; ++i) {
        cpu->r[i] = 0;
    }

    return cpu;
}

void cpu_delete(struct cpu *cpu) {
    free(cpu);
}

void cpu_print_info(const struct cpu *const cpu) {
    printf("CPU Model: %s\n", cpu->name);
    printf("CPU Status:\n");
    printf("GPRs: ");
    for(uint8_t i = 0;i < CPU_GPR_COUNT; ++i) {
        printf("r%d: %d", i, cpu->r[i]);
        if(i < CPU_GPR_COUNT-1) printf(", ");
    }
    printf("\n");

    printf("CPU FLAGS: %#08b\n", cpu->S);
}


void cpu_next_step(struct cpu *const cpu) {
    uint8_t first_byte = mem_read(cpu, cpu->pc);
    enum instructions instr = first_byte >> 3;
    uint8_t encoding_type = instructions_get_encoding_type(instr);
    uint8_t instr_size = instructions_get_size_of_encoding_type(encoding_type);

    instructions_exec(cpu, instr);

    cpu->pc += instr_size;
}
