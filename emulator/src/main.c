#include "emulator.h"
#include "memory.h"
#include <stdio.h>

int main() {
    const uint8_t instr_count_of_the_program = 6;
    const uint8_t test_program[] = {
        0b10001010,0b00010001, // ldi r2, 17
        0b10001001,0b00100000, // ldi r1, 32
        0b00001001,0b01000000, // add r1, r2
        0b10001011,0b00010100, // ldi r3, 20
        0b00010001,0b01100000, // sub r1, r3
        0b00000000,0b00100000, // mov r0, r1
    };

    struct emulator *emulator = emulator_new();
    emulator_init(emulator);

    mem_inject(emulator->cpu, CPU_BOOT_ADDR, test_program, sizeof(test_program));

    // while(!emulator->is_stopped) {
    //     emulator_next_step(emulator);
    // }

    for(int i = 0;i < instr_count_of_the_program; ++i) {
        emulator_next_step(emulator);
    }

    printf("\nCPU INFO\n");
    cpu_print_info(emulator->cpu);

    emulator_delete(emulator);

    return 0;
}
