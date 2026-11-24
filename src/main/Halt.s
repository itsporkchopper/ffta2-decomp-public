; Halt: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Halt
    .type Halt, @function
    .thumb
Halt:
    swi 0x6
    bx lr
    .size Halt, .-Halt
