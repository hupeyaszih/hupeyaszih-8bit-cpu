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

uint16_t mem_create_addr(uint8_t lo, uint8_t hi) {
    return ((uint16_t)lo << 8) | ((uint16_t)hi);
}

void mem_inject(struct cpu *const cpu, uint16_t addr, const uint8_t *const bytes, uint16_t len) {
    for(uint16_t i = 0;i < len; ++i) {
        mem_write(cpu, addr, bytes[i]);
    }
}
