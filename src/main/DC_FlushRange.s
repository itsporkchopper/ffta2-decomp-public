; DC_FlushRange: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DC_FlushRange
    .type DC_FlushRange, @function
    .arm
DC_FlushRange:
    mov r12, #0x0
    add r1, r1, r0
    bic r0, r0, #0x1f
.L_02007b88:
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r0, c7, c14, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt .L_02007b88
    bx lr
    .size DC_FlushRange, .-DC_FlushRange
