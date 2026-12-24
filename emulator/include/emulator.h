#ifndef EMULATOR_EMU_H
#define EMULATOR_EMU_H

#include <stdbool.h>

#include "cpu.h"

struct emulator {
    struct cpu *cpu;
    bool is_stopped;
};

struct emulator *emulator_new(void);
void emulator_delete(struct emulator *emulator);

void emulator_init(struct emulator *const emulator);

void emulator_next_step(struct emulator *const emulator);

#endif
