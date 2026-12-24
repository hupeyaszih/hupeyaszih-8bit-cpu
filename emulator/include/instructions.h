#ifndef EMULATOR_INSTRUCTIONS_H
#define EMULATOR_INSTRUCTIONS_H

#include <stdint.h>
enum instructions {
    MOV,
    ADD,
    SUB,
    DIVS,
    DIVU,
    MULS,
    MULU,
    SHL,
    SHRS,
    SHRU,
    AND,
    OR,
    XOR,
    NOT,
    NEG,
    LDM,
    STM,
    LDI,
    LDX,
    STX,
    SLTS,
    SLTU,
    BRZ,
    BRNZ,
    JUMP,
    CALL,
    RET,
    PUSH,
    POP
};

uint8_t instructions_get_encoding_type(enum instructions instr);
uint8_t instructions_get_size_of_encoding_type(uint8_t encoding_type);

#endif
