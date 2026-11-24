; OsCountZeroBits: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OsCountZeroBits
    .type OsCountZeroBits, @function
    .arm
OsCountZeroBits:
    clz r0, r0
    bx lr
    .size OsCountZeroBits, .-OsCountZeroBits
