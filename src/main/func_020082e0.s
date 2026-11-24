; func_020082e0: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_020082e0
    .type func_020082e0, @function
    .arm
func_020082e0:
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #0x1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
    .size func_020082e0, .-func_020082e0
