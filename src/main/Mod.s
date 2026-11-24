; Mod: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Mod
    .type Mod, @function
    .thumb
Mod:
    swi 0x9
    add r0, r1, #0
    bx lr
    .size Mod, .-Mod
    .short 0x7a65 ; original padding after the function
