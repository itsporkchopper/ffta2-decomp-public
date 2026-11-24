; DC_StoreRange: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DC_StoreRange
    .type DC_StoreRange, @function
    .arm
DC_StoreRange:
    add r1, r1, r0
    bic r0, r0, #0x1f
.L_02007b68:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt .L_02007b68
    bx lr
    .size DC_StoreRange, .-DC_StoreRange
