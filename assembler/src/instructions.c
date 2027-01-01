#include "instructions.h"
#include "hstrview.h"

uint8_t instructions_get_size_of_encoding_type(uint8_t encoding_type) {
    switch (encoding_type) {
        case 8:
            return 4;

        case 1:
            return 3;

        case 7:
        case 0:
        case 2:
        case 3:
        case 6:
            return 2;

        case 4:
        case 5:
            return 1;
        default: return 0;
    }
    return 0;
}

uint8_t instructions_get_encoding_type(enum instructions instr) {
    switch (instr) {
        case INSTRUCTIONS_MOV:
        case INSTRUCTIONS_ADD:
        case INSTRUCTIONS_SUB:
        case INSTRUCTIONS_DIVS:
        case INSTRUCTIONS_DIVU:
        case INSTRUCTIONS_MULS:
        case INSTRUCTIONS_MULU:
        case INSTRUCTIONS_SHL:
        case INSTRUCTIONS_SHRS:
        case INSTRUCTIONS_SHRU:
        case INSTRUCTIONS_AND:
        case INSTRUCTIONS_OR:
        case INSTRUCTIONS_XOR:
        case INSTRUCTIONS_SLTU:
        case INSTRUCTIONS_SLTS:
            return 6;

        case INSTRUCTIONS_NOT:
        case INSTRUCTIONS_NEG:
        case INSTRUCTIONS_PUSH:
        case INSTRUCTIONS_POP:
            return 5;

        case INSTRUCTIONS_LDM:
        case INSTRUCTIONS_STM:
            return 1;

        case INSTRUCTIONS_LDI:
            return 2;
        case INSTRUCTIONS_LDII:
            return 8;

        case INSTRUCTIONS_LDX:
        case INSTRUCTIONS_STX:
            return 3;

        case INSTRUCTIONS_BRZ:
        case INSTRUCTIONS_BRNZ:
            return 0;

        case INSTRUCTIONS_JUMP:
        case INSTRUCTIONS_CALL:
            return 7;

        case INSTRUCTIONS_RET:
            return 4;
        default: return 0;
    }
    return 0;
}


const char *instructions_get_instruction_name(enum instructions instr) {
    switch (instr) {
        case INSTRUCTIONS_MOV:  return "mov";
        case INSTRUCTIONS_ADD:  return "add";
        case INSTRUCTIONS_SUB:  return "sub";
        case INSTRUCTIONS_DIVS: return "divs";
        case INSTRUCTIONS_DIVU: return "divu";
        case INSTRUCTIONS_MULS: return "muls";
        case INSTRUCTIONS_MULU: return "mulu";
        case INSTRUCTIONS_SHL:  return "shl";
        case INSTRUCTIONS_SHRS: return "shrs";
        case INSTRUCTIONS_SHRU: return "shru";
        case INSTRUCTIONS_AND:  return "and";
        case INSTRUCTIONS_OR:   return "or";
        case INSTRUCTIONS_XOR:  return "xor";
        case INSTRUCTIONS_NOT:  return "not";
        case INSTRUCTIONS_NEG:  return "neg";
        case INSTRUCTIONS_LDM:  return "ldm";
        case INSTRUCTIONS_STM:  return "stm";
        case INSTRUCTIONS_LDI:  return "ldi";
        case INSTRUCTIONS_LDII: return "ldii";
        case INSTRUCTIONS_LDX:  return "ldx";
        case INSTRUCTIONS_STX:  return "stx";
        case INSTRUCTIONS_SLTS: return "slts";
        case INSTRUCTIONS_SLTU: return "sltu";
        case INSTRUCTIONS_BRZ:  return "brz";
        case INSTRUCTIONS_BRNZ: return "brnz";
        case INSTRUCTIONS_JUMP: return "jump";
        case INSTRUCTIONS_CALL: return "call";
        case INSTRUCTIONS_RET:  return "ret";
        case INSTRUCTIONS_PUSH: return "push";
        case INSTRUCTIONS_POP:  return "pop";
        default: return "undefined";
    }
    return "undefined";
}

enum instructions instructions_get_instruction_type_by_strview(const struct strview *const view) {
    for(enum instructions instr = 0; instr < INSTRUCTION_COUNT; ++instr) {
        const char *str = instructions_get_instruction_name(instr);

        if(strview_is_equal_str(view, str)) return instr;
    }
    return INSTRUCTION_COUNT;
}

uint8_t instructions_get_gpr_id_by_strview(const struct strview *const view) {
    if(strview_is_equal_str(view, "r0")) return 0;
    else if(strview_is_equal_str(view, "r1")) return 1;
    else if(strview_is_equal_str(view, "r2")) return 2;
    else if(strview_is_equal_str(view, "r3")) return 3;
    else if(strview_is_equal_str(view, "r4")) return 4;
    else if(strview_is_equal_str(view, "r5")) return 5;
    else if(strview_is_equal_str(view, "r6")) return 6;
    else if(strview_is_equal_str(view, "r7")) return 7;

    return -1;
}
