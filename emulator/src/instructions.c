#include "instructions.h"
#include "cpu.h"
#include "memory.h"
#include <stdint.h>
#include <stdio.h>

// in bytes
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
    }
    return 0;
}


const char *instructions_get_instruction_name(enum instructions instr) {
    switch (instr) {
        case INSTRUCTIONS_MOV: return "MOV";
        case INSTRUCTIONS_ADD: return "ADD";
        case INSTRUCTIONS_SUB: return "SUB";
        case INSTRUCTIONS_DIVS: return "DIVS";
        case INSTRUCTIONS_DIVU: return "DIVU";
        case INSTRUCTIONS_MULS: return "MULS";
        case INSTRUCTIONS_MULU: return "MULU";
        case INSTRUCTIONS_SHL: return "SHL";
        case INSTRUCTIONS_SHRS: return "SHRS";
        case INSTRUCTIONS_SHRU: return "SHRU";
        case INSTRUCTIONS_AND: return "AND";
        case INSTRUCTIONS_OR: return "OR";
        case INSTRUCTIONS_XOR: return "XOR";
        case INSTRUCTIONS_NOT: return "NOT";
        case INSTRUCTIONS_NEG: return "NEG";
        case INSTRUCTIONS_LDM: return "LDM";
        case INSTRUCTIONS_STM: return "STM";
        case INSTRUCTIONS_LDI: return "LDI";
        case INSTRUCTIONS_LDII: return "LDII";
        case INSTRUCTIONS_LDX: return "LDX";
        case INSTRUCTIONS_STX: return "STX";
        case INSTRUCTIONS_SLTS: return "SLTS";
        case INSTRUCTIONS_SLTU: return "SLTU";
        case INSTRUCTIONS_BRZ: return "BRZ";
        case INSTRUCTIONS_BRNZ: return "BRNZ";
        case INSTRUCTIONS_JUMP: return "JUMP";
        case INSTRUCTIONS_CALL: return "CALL";
        case INSTRUCTIONS_RET: return "RET";
        case INSTRUCTIONS_PUSH: return "PUSH";
        case INSTRUCTIONS_POP: return "POP";
    }
    return "UNDEFINED";
}


void instructions_exec(struct cpu *const cpu, enum instructions instr) {
    switch (instr) {
        case INSTRUCTIONS_MOV:  instructions_mov_exec(cpu);  break;
        case INSTRUCTIONS_ADD:  instructions_add_exec(cpu);  break;
        case INSTRUCTIONS_SUB:  instructions_sub_exec(cpu);  break;
        case INSTRUCTIONS_DIVS: instructions_divs_exec(cpu); break;
        case INSTRUCTIONS_DIVU: instructions_divu_exec(cpu); break;
        case INSTRUCTIONS_MULS: instructions_muls_exec(cpu); break;
        case INSTRUCTIONS_MULU: instructions_mulu_exec(cpu); break;

        case INSTRUCTIONS_SHL:  instructions_shl_exec(cpu);  break;
        case INSTRUCTIONS_SHRS: instructions_shrs_exec(cpu); break;
        case INSTRUCTIONS_SHRU: instructions_shru_exec(cpu); break;
        case INSTRUCTIONS_AND:  instructions_and_exec(cpu);  break;
        case INSTRUCTIONS_OR:   instructions_or_exec(cpu);   break;
        case INSTRUCTIONS_XOR:  instructions_xor_exec(cpu);  break;
        case INSTRUCTIONS_NOT:  instructions_not_exec(cpu);  break;
        case INSTRUCTIONS_NEG:  instructions_neg_exec(cpu);  break;

        case INSTRUCTIONS_LDM:  instructions_ldm_exec(cpu);  break;
        case INSTRUCTIONS_STM:  instructions_stm_exec(cpu);  break;
        case INSTRUCTIONS_LDI:  instructions_ldi_exec(cpu);  break;
        case INSTRUCTIONS_LDII: instructions_ldii_exec(cpu); break;
        case INSTRUCTIONS_LDX:  instructions_ldx_exec(cpu);  break;
        case INSTRUCTIONS_STX:  instructions_stx_exec(cpu);  break;

        case INSTRUCTIONS_SLTU: instructions_sltu_exec(cpu); break;
        case INSTRUCTIONS_SLTS: instructions_slts_exec(cpu); break;

        case INSTRUCTIONS_BRZ:  instructions_brz_exec(cpu);  break;
        case INSTRUCTIONS_BRNZ: instructions_brnz_exec(cpu); break;

        case INSTRUCTIONS_JUMP: instructions_jump_exec(cpu); break;
    }
}

static inline void instructions_increase_pc(struct cpu *const cpu, enum instructions instr) {
    uint8_t encoding_type = instructions_get_encoding_type(instr);
    uint8_t instr_size = instructions_get_size_of_encoding_type(encoding_type);
    cpu->pc += instr_size;
}

void instructions_mov_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte & 0b00000111;
    uint8_t src_reg = second_byte >> 5;

    cpu->r[dest_reg] = cpu->r[src_reg];

    instructions_increase_pc(cpu, INSTRUCTIONS_MOV);
}

void instructions_add_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val + src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_ADD);
}

void instructions_sub_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val - src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_SUB);
}
void instructions_divs_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    int8_t dest_val = cpu->r[dest_reg];
    int8_t src_val  = cpu->r[src_reg];

    int8_t res = dest_val / src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_DIVS);
}
void instructions_divu_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val / src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_DIVU);
}
void instructions_muls_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    int8_t dest_val = cpu->r[dest_reg];
    int8_t src_val  = cpu->r[src_reg];

    int8_t res = dest_val * src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_MULS);
}
void instructions_mulu_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val * src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_MULU);
}

void instructions_shl_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val << src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_SHL);
}
void instructions_shrs_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    int8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val >> src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_SHRS);
}
void instructions_shru_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val >> src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_SHRU);
}
void instructions_and_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val & src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_AND);
}
void instructions_or_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val | src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_OR);
}
void instructions_xor_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    cpu->r[dest_reg] = dest_val ^ src_val;

    instructions_increase_pc(cpu, INSTRUCTIONS_XOR);
}
void instructions_not_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t dest_val = cpu->r[dest_reg];
    cpu->r[dest_reg] = (uint8_t)(~dest_val);

    instructions_increase_pc(cpu, INSTRUCTIONS_NOT);
}
void instructions_neg_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t dest_val = cpu->r[dest_reg];

    cpu->r[dest_reg] = (uint8_t)(~dest_val) + 1u;

    instructions_increase_pc(cpu, INSTRUCTIONS_NEG);
}


void instructions_ldm_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);
    uint8_t third_byte  = mem_read(cpu, cpu->pc+2);

    uint8_t dest_reg = first_byte & 0b00000111;

    uint16_t src = ((uint16_t)second_byte << 8) | third_byte;

    cpu->r[dest_reg] = mem_read(cpu, src);

    instructions_increase_pc(cpu, INSTRUCTIONS_LDM);
}
void instructions_stm_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);
    uint8_t third_byte  = mem_read(cpu, cpu->pc+2);

    uint8_t src_reg = first_byte & 0b00000111;
    uint8_t src_val = cpu->r[src_reg];

    uint16_t dest = ((uint16_t)second_byte << 8) | third_byte;

    mem_write(cpu, dest, src_val);

    instructions_increase_pc(cpu, INSTRUCTIONS_STM);
}

void instructions_ldi_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte & 0b00000111;
    uint8_t src_imm  = second_byte;

    cpu->r[dest_reg] = src_imm;

    instructions_increase_pc(cpu, INSTRUCTIONS_LDI);
}
void instructions_ldii_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);
    uint8_t third_byte  = mem_read(cpu, cpu->pc+2);
    uint8_t fourth_byte = mem_read(cpu, cpu->pc+3);

    uint8_t dest_hi_reg = first_byte  & 0b00000111;
    uint8_t dest_lo_reg = second_byte >> 5;

    uint16_t src_imm = ((uint16_t)(second_byte & 0b00011111) << 11) | (third_byte << 3) | (fourth_byte >> 5);

    cpu->r[dest_hi_reg] = src_imm >> 8;
    cpu->r[dest_lo_reg] = src_imm & 0b0000000011111111;

    instructions_increase_pc(cpu, INSTRUCTIONS_LDII);
}

void instructions_ldx_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte & 0b00000111;
    uint8_t src_hi_reg = second_byte >> 5;
    uint8_t src_lo_reg = (second_byte & 0b00011100) >> 2;

    uint8_t src_hi = cpu->r[src_hi_reg];
    uint8_t src_lo = cpu->r[src_lo_reg];

    uint16_t src = ((uint16_t) src_hi << 8) | src_lo;

    cpu->r[dest_reg] = mem_read(cpu, src);

    instructions_increase_pc(cpu, INSTRUCTIONS_LDX);
}
void instructions_stx_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t src_reg = first_byte & 0b00000111;
    uint8_t src_val = cpu->r[src_reg];

    uint8_t dest_hi_reg = second_byte >> 5;
    uint8_t dest_lo_reg = (second_byte & 0b00011100) >> 2;

    uint8_t dest_hi = cpu->r[dest_hi_reg];
    uint8_t dest_lo = cpu->r[dest_lo_reg];

    uint16_t dest = ((uint16_t) dest_hi << 8) | dest_lo;

    mem_write(cpu, dest, src_val);

    instructions_increase_pc(cpu, INSTRUCTIONS_STX);
}

void instructions_slts_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    int8_t dest_val = cpu->r[dest_reg];
    int8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val < src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_SLTS);
}
void instructions_sltu_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte  & 0b00000111;
    uint8_t src_reg  = second_byte >> 5;

    uint8_t dest_val = cpu->r[dest_reg];
    uint8_t src_val  = cpu->r[src_reg];

    uint8_t res = dest_val < src_val;

    cpu->r[dest_reg] = res;

    instructions_increase_pc(cpu, INSTRUCTIONS_SLTU);
}

void instructions_brz_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t reg_hi = first_byte  & 0b00000111;
    uint8_t reg_lo = second_byte >> 5;

    uint8_t hi = cpu->r[reg_hi];
    uint8_t lo = cpu->r[reg_lo];

    uint16_t addr = ((uint16_t)hi << 8) | (uint16_t)lo;

    uint8_t cond_reg = (second_byte & 0b00011100) >> 2;
    uint8_t cond     = cpu->r[cond_reg];

    if(0 == cond) {
        cpu->pc = addr;
    }else {
        instructions_increase_pc(cpu, INSTRUCTIONS_BRZ);
    }
}
void instructions_brnz_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t reg_hi = first_byte  & 0b00000111;
    uint8_t reg_lo = second_byte >> 5;

    uint8_t hi = cpu->r[reg_hi];
    uint8_t lo = cpu->r[reg_lo];

    uint16_t addr = ((uint16_t)hi << 8) | (uint16_t)lo;

    uint8_t cond_reg = (second_byte & 0b00011100) >> 2;
    uint8_t cond     = cpu->r[cond_reg];

    if(0 != cond) {
        cpu->pc = addr;
    } else {
        instructions_increase_pc(cpu, INSTRUCTIONS_BRNZ);
    }
}

void instructions_jump_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t reg_hi = first_byte  & 0b00000111;
    uint8_t reg_lo = second_byte >> 5;

    uint8_t hi = cpu->r[reg_hi];
    uint8_t lo = cpu->r[reg_lo];

    uint16_t addr = ((uint16_t)hi << 8) | (uint16_t)lo;

    cpu->pc = addr;
}
