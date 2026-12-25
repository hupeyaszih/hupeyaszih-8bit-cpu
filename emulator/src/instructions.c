#include "instructions.h"
#include "cpu.h"
#include "memory.h"
#include <stdint.h>
#include <stdio.h>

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
        case INSTRUCTIONS_MOV: instructions_mov_exec(cpu); break;
        case INSTRUCTIONS_ADD: instructions_add_exec(cpu); break;
        case INSTRUCTIONS_SUB: instructions_sub_exec(cpu); break;
        case INSTRUCTIONS_LDI: instructions_ldi_exec(cpu); break;
    }
}

void instructions_mov_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte & 0b00000111;
    uint8_t src_reg = second_byte >> 5;

    cpu->r[dest_reg] = cpu->r[src_reg];
}

void instructions_ldi_exec(struct cpu *const cpu) {
    uint8_t first_byte  = mem_read(cpu, cpu->pc);
    uint8_t second_byte = mem_read(cpu, cpu->pc+1);

    uint8_t dest_reg = first_byte & 0b00000111;
    uint8_t src_imm  = second_byte;

    cpu->r[dest_reg] = src_imm;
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
}
