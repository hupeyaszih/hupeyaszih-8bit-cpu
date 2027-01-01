#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "hstrview.h"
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
    INSTRUCTIONS_LDII,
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
    INSTRUCTIONS_POP,
    INSTRUCTION_COUNT
};

uint8_t instructions_get_encoding_type(enum instructions instr);
uint8_t instructions_get_size_of_encoding_type(uint8_t encoding_type);

const char *instructions_get_instruction_name(enum instructions instr);

enum instructions instructions_get_instruction_type_by_strview(const struct strview *const view);
uint8_t instructions_get_gpr_id_by_strview(const struct strview *const view);

#endif
