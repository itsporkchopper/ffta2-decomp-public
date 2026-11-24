; func_02007bac: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02007bac
    .type func_02007bac, @function
    .arm
func_02007bac:
    mov r0, #0x0
    mcr p15, 0, r0, c7, c5, 0
    bx lr
    .size func_02007bac, .-func_02007bac
