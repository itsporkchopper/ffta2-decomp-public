; SoftReset: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global SoftReset
    .type SoftReset, @function
    .thumb
SoftReset:
    swi 0x0
    bx lr
    .size SoftReset, .-SoftReset
