; _fmul: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _fmul
    .type _fmul, @function
    .arm
_fmul:
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov r12, #0xff
    ands r3, r12, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq .L_02019668
    orr r0, r0, #0x80000000
    ands r12, r12, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne r12, #0xff
    beq .L_020196a8
    orr r1, r1, #0x80000000
.L_02019620:
    add r12, r3, r12
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl r12, r12, #0x1
    subs r12, r12, #0x7f
    bmi .L_02019734
    cmp r12, #0xfe
    bge .L_020197a0
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, r12, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_02019668:
    cmp r3, #0x0
    beq .L_020196bc
    movs r0, r0, lsl #1
    bne .L_02019790
    mov r12, r1, lsr #23
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq .L_0201969c
    cmp r12, #0xff
    blt .L_02019784
    cmp r1, #0x0
    beq .L_02019784
    b .L_02019790
.L_0201969c:
    cmp r1, #0x0
    beq .L_02019798
    b .L_02019784
.L_020196a8:
    cmp r12, #0x0
    beq .L_02019718
.L_020196b0:
    movs r1, r1, lsl #1
    bne .L_02019790
    b .L_02019784
.L_020196bc:
    movs r0, r0, lsl #1
    beq .L_020196f4
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #0x1
    mov r12, r1, lsr #23
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq .L_02019718
    cmp r12, #0xff
    beq .L_020196b0
    orr r1, r1, #0x80000000
    b .L_02019620
.L_020196f4:
    mov r12, r1, lsr #23
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq .L_020197c4
    cmp r12, #0xff
    blt .L_020197c4
    cmp r1, #0x0
    beq .L_02019798
    b .L_02019790
.L_02019718:
    movs r1, r1, lsl #1
    beq .L_020197c4
    mov r1, r1, lsr #1
    clz r12, r1
    movs r1, r1, lsl r12
    rsb r12, r12, #0x1
    b .L_02019620
.L_02019734:
    cmn r12, #0x18
    beq .L_0201977c
    bmi .L_020197bc
    cmp r1, #0x0
    orrne r0, r0, #0x1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb r12, r12, #0x0
    orr r0, r2, r0, lsr r12
    rsb r12, r12, #0x18
    movs r1, r3, lsl r12
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_0201977c:
    mov r0, r0, lsl #1
    b .L_020197ac
.L_02019784:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_02019790:
    mvn r0, #0x80000000
    bx lr
.L_02019798:
    mvn r0, #0x80000000
    bx lr
.L_020197a0:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_020197ac:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #0x1
    bx lr
.L_020197bc:
    mov r0, r2
    bx lr
.L_020197c4:
    mov r0, r2
    bx lr
    .size _fmul, .-_fmul
