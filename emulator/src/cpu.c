#include "cpu.h"
#include <stdio.h>
#include <stdlib.h>

struct cpu *cpu_new() {
    struct cpu *cpu = calloc(1, sizeof(struct cpu));
    cpu->name = "Hupeyaszih 8-bit CPU";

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
