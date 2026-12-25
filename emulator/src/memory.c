#include "memory.h"
#include <string.h>

void mem_initialize_cpu_mem(struct cpu *const cpu) {
    memset(cpu->mem, 0, CPU_MEM_SIZE);
}


void mem_write(struct cpu *const cpu, uint16_t addr, uint8_t val) {
    cpu->mem[addr] = val;
}

uint8_t mem_read(struct cpu *const cpu, uint16_t addr) {
    return cpu->mem[addr];
}

//Helpers

uint16_t u16_from_hi_lo(uint8_t hi, uint8_t lo) {
    return ((uint16_t)hi << 8) | ((uint16_t)lo);
}

void mem_inject(struct cpu *const cpu, uint16_t addr, const uint8_t *const bytes, uint16_t len) {
    for(uint16_t i = 0;i < len; ++i) {
        mem_write(cpu, addr+i, bytes[i]);
    }
}
