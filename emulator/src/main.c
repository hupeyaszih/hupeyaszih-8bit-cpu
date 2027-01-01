#include "emulator.h"
#include "memory.h"
#include <stdio.h>

int main() {
    // const uint8_t test_program[] = {
    //     0b10001010, 0b00010001, // ldi r2, 17
    //     0b10001001, 0b00100000, // ldi r1, 32
    //     0b00001001, 0b01000000, // add r1, r2
    //     0b10001011, 0b00010100, // ldi r3, 20
    //     0b00010001, 0b01100000, // sub r1, r3
    //     0b10001010, 0b00000001, // ldi r2, 1
    //     0b00001001, 0b01000000, // add r1, r2
    //     0b10001010, 0b00001010, // ldi r2, 10
    //     0b00100001, 0b01000000, // divu r1, r2
    //     0b10001010, 0b00000100, // ldi r2, 4
    //     0b00110001, 0b01000000, // mulu r1, r2
    //     0b00000000, 0b00100000, // mov r0, r1
    //     0b10001101, 0b00100000, // ldi r5, 32
    //     0b10000101, 0xDD, 0xFF, // stm r5, 0xDDFF
    //     0b01111110, 0xDD, 0xFF, // ldm r6, 0xDDFF
    //     0b10010100, 0b10111011, 0b10111111, 0b11100000, // ldii r4, r5, 0xDDFF
    //     0b10011001, 0b10010100, // ldx r1, r4, r5
    //     0b10110111, 0b10000000, // sltu r7, r4
    //     0b10010010, 0b01100000, 0b00000101, 0b10000000, // ldii r2, r3, 0x2C
    //     0b11001010, 0b01100000, // jump r2, r3
    // };

    // 20 = 0x14
    const uint8_t test_program[] = {
0b10001001,
0000000000,
0b10001011,
0b00000001,
0b10010110,
0b11100000,
0b00000011,
0b01000000,
0b11000110,
0b11100100,
0b10001011,
0b00000010,
0b10010110,
0b11100000,
0b00000010,
0b01000000,
0b11001110,
0b11100000,
0b10001011,
0b00100000,
0b10010110,
0b11100000,
0b00000100,
0b01000000,
0b11001110,
0b11100000,
0b10001011,
0b01000000,
0b10010110,
0b11100000,
0b00000100,
0b01000000,
0b11001110,
0b11100000,
0b10010110,
0b11100000,
0b00000100,
0b11000000,
0b11001110,
0b11100000,
    };

    struct emulator *emulator = emulator_new();
    emulator_init(emulator);

    mem_inject(emulator->cpu, CPU_BOOT_ADDR, test_program, sizeof(test_program));

    while(!emulator->is_stopped) {
        emulator_next_step(emulator);
    }

    printf("\nCPU INFO\n");
    cpu_print_info(emulator->cpu);

    emulator_delete(emulator);

    return 0;
}
