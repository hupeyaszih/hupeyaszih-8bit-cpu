#ifndef EMULATOR_MEMORY_H
#define EMULATOR_MEMORY_H

#include "cpu.h"
#include <stdint.h>

void mem_initialize_cpu_mem(struct cpu *const cpu);

void mem_write(struct cpu *const cpu, uint16_t addr, uint8_t val);
uint8_t mem_read(struct cpu *const cpu, uint16_t addr);

// Helpers
uint16_t u16_from_hi_lo(uint8_t hi, uint8_t lo);
void mem_inject(struct cpu *const cpu, uint16_t addr, const uint8_t *const bytes, uint16_t len);

#endif
