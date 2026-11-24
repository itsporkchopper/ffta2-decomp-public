; _f2d: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _f2d
    .type _f2d, @function
    .arm
_f2d:
    and r2, r0, #0x80000000
    mov r12, r0, lsr #23
    mov r3, r0, lsl #9
    ands r12, r12, #0xff
    beq .L_02019494
    cmp r12, #0xff
    beq .L_020194c0
.L_02019480:
    add r12, r12, #0x380
    mov r0, r3, lsl #20
    orr r1, r2, r3, lsr #12
    orr r1, r1, r12, lsl #20
    bx lr
.L_02019494:
    cmp r3, #0x0
    bne .L_020194a8
    mov r1, r2
    mov r0, #0x0
    bx lr
.L_020194a8:
    mov r3, r3, lsr #1
    clz r12, r3
    movs r3, r3, lsl r12
    rsb r12, r12, #0x1
    add r3, r3, r3
    b .L_02019480
.L_020194c0:
    cmp r3, #0x0
    bhi .L_020194d8
    ldr r1, .L_020194e4
    orr r1, r1, r2
    mov r0, #0x0
    bx lr
.L_020194d8:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    bx lr
.L_020194e4:
    .word 0x7ff00000
    .size _f2d, .-_f2d
