# Hupeyaszih 8bit Synchronous CPU
Educational 8bit CPU, aiming to be verified via an emulator and realized on PCB in the final version.

## Status
> [!WARNING]
> The project is still under development!

- **Current Version**: v0.2
- **Architecture Draft**: `docs/v0.2-draft.pdf`

## Architectural Highlights
- **Instruction Format**: variable-width encoding; 30-instruction ISA (including `nop`).
- **Registers**: 8 general-purpose registers (`r0`-`r7`, 8-bit), stack register (`rs`, 16-bit), program counter (`pc`, 16-bit), and flags register (`S`, 8-bit).
- **Memory Map (64KiB)**:
    - `0x0000`-`0xDBFF`: Shared / free memory & downward-growing stack (55KiB)
    - `0xDC00`-`0xDFFF`: Reserved / MMIO (1KiB)
    - `0xE000`-`0xFFFF`: Video memory / VRAM (8KiB, `128x64`. `0b00RRGGBB`)
