; _ll_ufrom_d: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _ll_ufrom_d
    .type _ll_ufrom_d, @function
    .arm
_ll_ufrom_d:
    tst r1, #0x80000000
    bne .L_02017fd0
    ldr r2, .L_02017ff4
    subs r2, r2, r1, lsr #20
    blt .L_02017fe8
    cmp r2, #0x40
    bge .L_02017fc4
    mov r12, r1, lsl #11
    orr r12, r12, #0x80000000
    orr r12, r12, r0, lsr #21
    cmp r2, #0x20
    ble .L_02017fac
    sub r2, r2, #0x20
    mov r1, #0x0
    mov r0, r12, lsr r2
    bx lr
.L_02017fac:
    mov r3, r0, lsl #11
    mov r1, r12, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, r12, lsl r2
    bx lr
.L_02017fc4:
    mov r1, #0x0
    mov r0, #0x0
    bx lr
.L_02017fd0:
    cmn r1, #0x100000
    cmpeq r0, #0x0
    bhi .L_02017fe8
    mov r1, #0x0
    mov r0, #0x0
    bx lr
.L_02017fe8:
    mvn r1, #0x0
    mvn r0, #0x0
    bx lr
.L_02017ff4:
    .word 0x0000043e
    .size _ll_ufrom_d, .-_ll_ufrom_d
