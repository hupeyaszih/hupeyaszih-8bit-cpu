#ifndef EMULATOR_INSTRUCTIONS_H
#define EMULATOR_INSTRUCTIONS_H

#include "cpu.h"
#include <stdint.h>
enum instructions {
    INSTRUCTIONS_MOV,
    INSTRUCTIONS_ADD,
    INSTRUCTIONS_SUB,
    INSTRUCTIONS_DIVS,
    INSTRUCTIONS_DIVU,
    INSTRUCTIONS_MULS,
    INSTRUCTIONS_MULU,
    INSTRUCTIONS_SHL,
    INSTRUCTIONS_SHRS,
    INSTRUCTIONS_SHRU,
    INSTRUCTIONS_AND,
    INSTRUCTIONS_OR,
    INSTRUCTIONS_XOR,
    INSTRUCTIONS_NOT,
    INSTRUCTIONS_NEG,
    INSTRUCTIONS_LDM,
    INSTRUCTIONS_STM,
    INSTRUCTIONS_LDI,
    INSTRUCTIONS_LDX,
    INSTRUCTIONS_STX,
    INSTRUCTIONS_SLTS,
    INSTRUCTIONS_SLTU,
    INSTRUCTIONS_BRZ,
    INSTRUCTIONS_BRNZ,
    INSTRUCTIONS_JUMP,
    INSTRUCTIONS_CALL,
    INSTRUCTIONS_RET,
    INSTRUCTIONS_PUSH,
    INSTRUCTIONS_POP
};

uint8_t instructions_get_encoding_type(enum instructions instr);
uint8_t instructions_get_size_of_encoding_type(uint8_t encoding_type);

const char *instructions_get_instruction_name(enum instructions instr);

void instructions_exec(struct cpu *const cpu, enum instructions instr);

typedef void (*instr_exec)(struct cpu *const cpu);

void instructions_mov_exec(struct cpu *const cpu);
void instructions_add_exec(struct cpu *const cpu);
void instructions_sub_exec(struct cpu *const cpu);
void instructions_ldi_exec(struct cpu *const cpu);
#endif
