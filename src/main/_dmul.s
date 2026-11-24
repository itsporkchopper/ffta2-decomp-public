; _dmul: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dmul
    .type _dmul, @function
    .arm
_dmul:
    stmfd sp!, {r4-r7, lr}
    eor lr, r1, r3
    and lr, lr, #0x80000000
    mov r12, r1, lsr #20
    mov r1, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    movs r6, r12, lsl #21
    cmnne r6, #0x200000
    beq .L_0201817c
    orr r1, r1, #0x80000000
    bic r12, r12, #0x800
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    cmnne r5, #0x200000
    beq .L_020181c4
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
.L_020180c8:
    add r12, r4, r12
    umull r5, r4, r0, r2
    umull r7, r6, r0, r3
    adds r4, r7, r4
    adc r6, r6, #0x0
    umull r7, r0, r1, r2
    adds r4, r7, r4
    adcs r0, r0, r6
    umull r7, r2, r1, r3
    adc r1, r2, #0x0
    adds r0, r0, r7
    adc r1, r1, #0x0
    orrs r4, r4, r5
    orrne r0, r0, #0x1
    cmp r1, #0x0
    blt .L_02018114
    sub r12, r12, #0x1
    adds r0, r0, r0
    adc r1, r1, r1
.L_02018114:
    add r12, r12, #0x2
    subs r12, r12, #0x400
    bmi .L_020182b0
    beq .L_020182b0
    mov r6, r12, lsl #20
    cmn r6, #0x100000
    bmi .L_020183b0
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_0201817c:
    bics r12, r12, #0x800
    beq .L_020181d8
    orrs r6, r0, r1, lsl #1
    bne .L_02018364
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    beq .L_020181b8
    cmn r5, #0x200000
    bne .L_02018350
    orrs r5, r2, r3, lsl #1
    beq .L_02018350
    b .L_02018364
.L_020181b8:
    orrs r5, r3, r2
    beq .L_02018378
    b .L_02018350
.L_020181c4:
    bics r4, r4, #0x800
    beq .L_0201826c
    orrs r6, r2, r3, lsl #1
    bne .L_02018364
    b .L_02018350
.L_020181d8:
    orrs r6, r0, r1, lsl #1
    beq .L_02018240
    mov r12, #0x1
    cmp r1, #0x0
    bne .L_020181fc
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0x0
    bmi .L_02018218
.L_020181fc:
    clz r6, r1
    movs r1, r1, lsl r6
    rsb r6, r6, #0x20
    orr r1, r1, r0, lsr r6
    rsb r6, r6, #0x20
    mov r0, r0, lsl r6
    sub r12, r12, r6
.L_02018218:
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    cmnne r5, #0x200000
    beq .L_020181c4
    orr r3, r3, #0x80000000
    bic r4, r4, #0x800
    b .L_020180c8
.L_02018240:
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r5, r4, lsl #21
    beq .L_020183c4
    cmn r5, #0x200000
    bne .L_020183c4
    orrs r6, r2, r3, lsl #1
    beq .L_02018378
    b .L_02018364
.L_0201826c:
    orrs r5, r2, r3, lsl #1
    beq .L_020183c4
    mov r4, #0x1
    cmp r3, #0x0
    bne .L_02018290
    sub r4, r4, #0x20
    movs r3, r2
    mov r2, #0x0
    bmi .L_020180c8
.L_02018290:
    clz r6, r3
    movs r3, r3, lsl r6
    rsb r6, r6, #0x20
    orr r3, r3, r2, lsr r6
    rsb r6, r6, #0x20
    mov r2, r2, lsl r6
    sub r4, r4, r6
    b .L_020180c8
.L_020182b0:
    cmn r12, #0x34
    beq .L_02018348
    bmi .L_020183a0
    mov r2, r1
    mov r3, r0
    add r4, r12, #0x34
    cmp r4, #0x20
    movge r2, r3
    movge r3, #0x0
    subge r4, r4, #0x20
    rsb r5, r4, #0x20
    mov r2, r2, lsl r4
    orr r2, r2, r3, lsr r5
    movs r3, r3, lsl r4
    orrne r2, r2, #0x1
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0x0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    cmp r2, #0x0
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4-r7, lr}
    bxeq lr
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_02018348:
    orr r0, r0, r1, lsl #1
    b .L_02018388
.L_02018350:
    ldr r1, .L_020183d4
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_02018364:
    mov r1, r3
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_02018378:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_02018388:
    movs r2, r0
    mov r1, lr
    mov r0, #0x0
    addne r0, r0, #0x1
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_020183a0:
    mov r1, lr
    mov r0, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_020183b0:
    ldr r1, .L_020183d4
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_020183c4:
    mov r1, lr
    mov r0, #0x0
    ldmfd sp!, {r4-r7, lr}
    bx lr
.L_020183d4:
    .word 0x7ff00000
    .size _dmul, .-_dmul
