; func_02007bb8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02007bb8
    .type func_02007bb8, @function
    .arm
func_02007bb8:
    add r1, r1, r0
    bic r0, r0, #0x1f
.L_02007bc0:
    mcr p15, 0, r0, c7, c5, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt .L_02007bc0
    bx lr
    .size func_02007bb8, .-func_02007bb8
