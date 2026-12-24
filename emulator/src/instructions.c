#include "instructions.h"
#include <stdint.h>

// in bytes
uint8_t instructions_get_size_of_encoding_type(uint8_t encoding_type) {
    switch (encoding_type) {
        case 0:
        case 1:
        case 7:
            return 3;

        case 2:
        case 3:
        case 6:
            return 2;

        case 4:
        case 5:
            return 1;
    }
    return 0;
}

uint8_t instructions_get_encoding_type(enum instructions instr) {
    switch (instr) {
        case MOV:
        case ADD:
        case SUB:
        case DIVS:
        case DIVU:
        case MULS:
        case MULU:
        case SHL:
        case SHRS:
        case SHRU:
        case AND:
        case OR:
        case XOR:
        case SLTU:
        case SLTS:
            return 6;

        case NOT:
        case NEG:
        case PUSH:
        case POP:
            return 5;

        case LDM:
        case STM:
            return 1;

        case LDI:
            return 2;

        case LDX:
        case STX:
            return 3;

        case BRZ:
        case BRNZ:
            return 0;

        case JUMP:
        case CALL:
            return 7;

        case RET:
            return 4;
    }
    return 0;
}
