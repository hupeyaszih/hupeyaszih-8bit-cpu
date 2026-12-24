#ifndef EMULATOR_INSTRUCTIONS_H
#define EMULATOR_INSTRUCTIONS_H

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

#endif
