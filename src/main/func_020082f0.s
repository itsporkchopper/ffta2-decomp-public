; func_020082f0: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_020082f0
    .type func_020082f0, @function
    .arm
func_020082f0:
    mrc p15, 0, r2, c5, c0, 2
    bic r2, r2, r0
    orr r2, r2, r1
    mcr p15, 0, r2, c5, c0, 2
    bx lr
    .size func_020082f0, .-func_020082f0
