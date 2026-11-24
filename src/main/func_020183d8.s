; func_020183d8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern data_02121990
    .global func_020183d8
    .type func_020183d8, @function
    .arm
func_020183d8:
    stmfd sp!, {r4-r6, lr}
    ldr r2, .L_02018568
    cmp r1, r2
    bcs .L_02018524
    movs r12, r1, lsr #20
    beq .L_020184d0
    bic r1, r1, r2
    orr r1, r1, #0x100000
.L_020183f8:
    movs r12, r12, asr #1
    bcs .L_0201840c
    sub r12, r12, #0x1
    movs r0, r0, lsl #1
    adc r1, r1, r1
.L_0201840c:
    movs r3, r0, lsl #1
    adc r1, r1, r1
    mov r2, #0x0
    mov r4, #0x0
    mov lr, #0x200000
.L_02018420:
    add r6, r4, lr
    cmp r6, r1
    addle r4, r6, lr
    suble r1, r1, r6
    addle r2, r2, lr
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne .L_02018420
    mov r0, #0x0
    mov r5, #0x0
    cmp r1, r4
    cmpeq r3, #0x80000000
    bcc .L_02018468
    subs r3, r3, #0x80000000
    sbc r1, r1, r4
    add r4, r4, #0x1
    mov r0, #0x80000000
.L_02018468:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    mov lr, #0x40000000
.L_02018474:
    add r6, r5, lr
    cmp r4, r1
    cmpeq r6, r3
    bhi .L_02018494
    add r5, r6, lr
    subs r3, r3, r6
    sbc r1, r1, r4
    add r0, r0, lr
.L_02018494:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne .L_02018474
    orrs r1, r1, r3
    biceq r0, r0, #0x1
    movs r1, r2, lsr #1
    movs r0, r0, rrx
    adcs r0, r0, #0x0
    adc r1, r1, #0x0
    add r1, r1, #0x20000000
    sub r1, r1, #0x100000
    add r1, r1, r12, lsl #20
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_020184d0:
    cmp r1, #0x0
    bne .L_02018500
    cmp r0, #0x0
    ldmeqfd sp!, {r4-r6, lr}
    bxeq lr
    mvn r12, #0x13
    clz r5, r0
    movs r0, r0, lsl r5
    sub r12, r12, r5
    mov r1, r0, lsr #11
    mov r0, r0, lsl #21
    b .L_020183f8
.L_02018500:
    clz r2, r1
    movs r1, r1, lsl r2
    rsb r2, r2, #0x2b
    mov r1, r1, lsr #11
    orr r1, r1, r0, lsr r2
    rsb r2, r2, #0x20
    mov r0, r0, lsl r2
    rsb r12, r2, #0x1
    b .L_020183f8
.L_02018524:
    tst r1, #0x80000000
    beq .L_02018540
    bics r3, r1, #0x80000000
    cmpeq r0, #0x0
    ldmeqfd sp!, {r4-r6, lr}
    bxeq lr
    b .L_0201854c
.L_02018540:
    orrs r2, r0, r1, lsl #12
    ldmeqfd sp!, {r4-r6, lr}
    bxeq lr
.L_0201854c:
    ldr r2, .L_0201856c
    orr r1, r1, r2
    ldr r3, .L_02018570
    mov r4, #0x21
    str r4, [r3]
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_02018568:
    .word 0x7ff00000
.L_0201856c:
    .word 0x7ff80000
.L_02018570:
    .word data_02121990
    .size func_020183d8, .-func_020183d8
