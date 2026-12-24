#include "cpu.h"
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
    printf("CPU Model: %s", cpu->name);
}



void cpu_next_step(struct cpu *const cpu) {
    // fetch
    
    
    //decode
    
    
    //execute


}
