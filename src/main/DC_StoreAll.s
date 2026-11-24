; DC_StoreAll: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DC_StoreAll
    .type DC_StoreAll, @function
    .arm
DC_StoreAll:
    mov r1, #0x0
.L_02007ae8:
    mov r0, #0x0
.L_02007aec:
    orr r2, r1, r0
    mcr p15, 0, r2, c7, c10, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt .L_02007aec
    add r1, r1, #0x40000000
    cmp r1, #0x0
    bne .L_02007ae8
    bx lr
    .size DC_StoreAll, .-DC_StoreAll
