; func_02007b10: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02007b10
    .type func_02007b10, @function
    .arm
func_02007b10:
    mov r12, #0x0
    mov r1, #0x0
.L_02007b18:
    mov r0, #0x0
.L_02007b1c:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r2, c7, c14, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt .L_02007b1c
    add r1, r1, #0x40000000
    cmp r1, #0x0
    bne .L_02007b18
    bx lr
    .size func_02007b10, .-func_02007b10
