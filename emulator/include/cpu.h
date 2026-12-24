#ifndef EMULATOR_CPU_H
#define EMULATOR_CPU_H

#define CPU_MEM_SIZE 65536
#define CPU_MEM_COUNT (CPU_MEM_SIZE-1)

// GPR = General Purpose Register
#define CPU_GPR_COUNT 8

#include <stdint.h>
struct cpu {
    const char *name;

    uint8_t mem[CPU_MEM_COUNT];
};

struct cpu *cpu_new();
void cpu_delete(struct cpu *cpu);

void cpu_print_info(const struct cpu *const cpu);

void cpu_next_step(struct cpu *const cpu);
#endif
