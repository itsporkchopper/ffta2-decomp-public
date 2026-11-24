; Sqrt: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Sqrt
    .type Sqrt, @function
    .thumb
Sqrt:
    swi 0xd
    bx lr
    .size Sqrt, .-Sqrt
