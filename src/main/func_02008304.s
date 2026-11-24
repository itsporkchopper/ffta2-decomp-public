; func_02008304: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008304
    .type func_02008304, @function
    .arm
func_02008304:
    mcr p15, 0, r0, c6, c1, 0
    bx lr
    .size func_02008304, .-func_02008304
