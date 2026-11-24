; func_02007ad8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02007ad8
    .type func_02007ad8, @function
    .arm
func_02007ad8:
    mov r0, #0x0
    mcr p15, 0, r0, c7, c6, 0
    bx lr
    .size func_02007ad8, .-func_02007ad8
