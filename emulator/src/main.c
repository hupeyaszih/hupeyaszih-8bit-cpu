#include "emulator.h"

int main() {
    struct emulator *emulator = emulator_new();
    emulator_init(emulator);

    while(!emulator->is_stopped) {
        emulator_next_step(emulator);
    }

    emulator_delete(emulator);

    return 0;
}
