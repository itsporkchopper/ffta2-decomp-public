; DC_InvalidateRange: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DC_InvalidateRange
    .type DC_InvalidateRange, @function
    .arm
DC_InvalidateRange:
    add r1, r1, r0
    bic r0, r0, #0x1f
.L_02007b4c:
    mcr p15, 0, r0, c7, c6, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt .L_02007b4c
    bx lr
    .size DC_InvalidateRange, .-DC_InvalidateRange
