; DC_InvalidateAll: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DC_InvalidateAll
    .type DC_InvalidateAll, @function
    .arm
DC_InvalidateAll:
    mov r0, #0x0
    mcr p15, 0, r0, c7, c6, 0
    bx lr
    .size DC_InvalidateAll, .-DC_InvalidateAll
