#ifndef EMULATOR_MEMORY_H
#define EMULATOR_MEMORY_H

#include "cpu.h"
#include <stdint.h>
uint8_t *mem_initialize_cpu_mem(struct cpu *const cpu);

#endif
