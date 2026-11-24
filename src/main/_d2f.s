; _d2f: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _d2f
    .type _d2f, @function
    .arm
_d2f:
    and r2, r1, #0x80000000
    mov r12, r1, lsr #20
    bics r12, r12, #0x800
    beq .L_02017e94
    mov r3, r12, lsl #21
    cmn r3, #0x200000
    bcs .L_02017e78
    subs r12, r12, #0x380
    bls .L_02017ea4
    cmp r12, #0xff
    bge .L_02017f14
    mov r1, r1, lsl #12
    orr r3, r2, r1, lsr #9
    orr r3, r3, r0, lsr #29
    movs r1, r0, lsl #3
    orr r0, r3, r12, lsl #23
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_02017e78:
    orrs r3, r0, r1, lsl #12
    bne .L_02017e8c
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_02017e8c:
    mvn r0, #0x80000000
    bx lr
.L_02017e94:
    orrs r3, r0, r1, lsl #12
    bne .L_02017f0c
    mov r0, r2
    bx lr
.L_02017ea4:
    cmn r12, #0x17
    beq .L_02017ef8
    bmi .L_02017f0c
    mov r1, r1, lsl #11
    orr r1, r1, #0x80000000
    mov r3, r1, lsr #8
    orr r3, r3, r0, lsr #29
    rsb r12, r12, #0x1
    movs r1, r0, lsl #3
    orr r0, r2, r3, lsr r12
    rsb r12, r12, #0x20
    mov r3, r3, lsl r12
    orrne r3, r3, #0x1
    movs r1, r3
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_02017ef8:
    orr r0, r0, r1, lsl #12
    movs r1, r0
    mov r0, r2
    addne r0, r0, #0x1
    bx lr
.L_02017f0c:
    mov r0, r2
    bx lr
.L_02017f14:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
    .size _d2f, .-_d2f
