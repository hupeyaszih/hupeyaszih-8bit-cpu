#ifndef EMULATOR_CPU_H
#define EMULATOR_CPU_H

#define CPU_MEM_SIZE 65536
#define CPU_MEM_COUNT (CPU_MEM_SIZE-1)

#define CPU_DEFAULT_S_REG 0b00000000
#define CPU_BOOT_ADDR  0x0000
#define CPU_STACK_ADDR 0xDBFF

// GPR = General Purpose Register
#define CPU_GPR_COUNT 8

#include <stdint.h>
struct cpu {
    const char *name;
    uint8_t r[8]; // GPRs
    uint8_t S;
    uint16_t rs, pc;

    uint8_t mem[CPU_MEM_COUNT];
};

struct cpu *cpu_new();
void cpu_delete(struct cpu *cpu);

void cpu_print_info(const struct cpu *const cpu);

void cpu_next_step(struct cpu *const cpu);
#endif
