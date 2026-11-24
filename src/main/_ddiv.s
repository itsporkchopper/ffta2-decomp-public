; _ddiv: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _ddiv
    .type _ddiv, @function
    .arm
_ddiv:
    stmfd sp!, {r4-r6, lr}
    ldr lr, .L_0201a684
    eor r4, r1, r3
    ands r12, lr, r1, lsr #19
    cmpne r12, lr
    beq .L_0201a4f0
    bic r1, r1, lr, lsl #20
    orr r1, r1, #0x100000
    add r12, r12, r4, lsr #31
.L_0201a168:
    ands r4, lr, r3, lsr #19
    cmpne r4, lr
    beq .L_0201a588
    bic r3, r3, lr, lsl #20
    orr r3, r3, #0x100000
.L_0201a17c:
    sub r12, r12, r4
    cmp r1, r3
    cmpeq r0, r2
    bcs .L_0201a198
    adds r0, r0, r0
    adc r1, r1, r1
    sub r12, r12, #0x2
.L_0201a198:
    sub r4, pc, #0x24
    ldrb lr, [r4, r3, lsr #12]
    rsbs r2, r2, #0x0
    rsc r3, r3, #0x0
    mov r4, #0x20000000
    mla r5, lr, r3, r4
    mov r6, r3, lsl #10
    mov r5, r5, lsr #7
    mul lr, r5, lr
    orr r6, r6, r2, lsr #22
    mov lr, lr, lsr #13
    mul r5, lr, r6
    mov r6, r1, lsl #10
    orr r6, r6, r0, lsr #22
    mov r5, r5, lsr #16
    mul r5, lr, r5
    mov lr, lr, lsl #14
    add lr, lr, r5, lsr #16
    umull r5, r6, lr, r6
    umull r4, r5, r6, r2
    mla r5, r3, r6, r5
    mov r4, r4, lsr #26
    orr r4, r4, r5, lsl #6
    add r4, r4, r0, lsl #2
    umull lr, r5, r4, lr
    mov r4, #0x0
    adds r5, r5, r6, lsl #24
    adc r4, r4, r6, lsr #8
    cmp r12, #0x800
    bge .L_0201a37c
    add r12, r12, #0x7f0
    adds r12, r12, #0xc
    bmi .L_0201a394
    orr r1, r4, r12, lsl #31
    bic r12, r12, #0x1
    add r1, r1, r12, lsl #19
    tst lr, #0x80000000
    bne .L_0201a26c
    rsbs r2, r2, #0x0
    mov r4, r4, lsl #1
    add r4, r4, r5, lsr #31
    mul lr, r2, r4
    mov r6, #0x0
    mov r4, r5, lsl #1
    orr r4, r4, #0x1
    umlal r6, lr, r4, r2
    rsc r3, r3, #0x0
    mla lr, r4, r3, lr
    cmp lr, r0, lsl #21
    bmi .L_0201a26c
    mov r0, r5
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a26c:
    adds r0, r5, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
    .byte 0xff, 0xff, 0xfe, 0xfd, 0xfc, 0xfb, 0xfa, 0xf9, 0xf8, 0xf7, 0xf6, 0xf5, 0xf4, 0xf3, 0xf2, 0xf1
    .byte 0xf0, 0xf0, 0xef, 0xee, 0xed, 0xec, 0xeb, 0xea, 0xea, 0xe9, 0xe8, 0xe7, 0xe6, 0xe6, 0xe5, 0xe4
    .byte 0xe3, 0xe2, 0xe2, 0xe1, 0xe0, 0xdf, 0xdf, 0xde, 0xdd, 0xdc, 0xdc, 0xdb, 0xda, 0xd9, 0xd9, 0xd8
    .byte 0xd7, 0xd7, 0xd6, 0xd5, 0xd4, 0xd4, 0xd3, 0xd2, 0xd2, 0xd1, 0xd0, 0xd0, 0xcf, 0xce, 0xce, 0xcd
    .byte 0xcc, 0xcc, 0xcb, 0xcb, 0xca, 0xc9, 0xc9, 0xc8, 0xc8, 0xc7, 0xc6, 0xc6, 0xc5, 0xc5, 0xc4, 0xc3
    .byte 0xc3, 0xc2, 0xc2, 0xc1, 0xc0, 0xc0, 0xbf, 0xbf, 0xbe, 0xbe, 0xbd, 0xbd, 0xbc, 0xbc, 0xbb, 0xba
    .byte 0xba, 0xb9, 0xb9, 0xb8, 0xb8, 0xb7, 0xb7, 0xb6, 0xb6, 0xb5, 0xb5, 0xb4, 0xb4, 0xb3, 0xb3, 0xb2
    .byte 0xb2, 0xb1, 0xb1, 0xb0, 0xb0, 0xaf, 0xaf, 0xaf, 0xae, 0xae, 0xad, 0xad, 0xac, 0xac, 0xab, 0xab
    .byte 0xaa, 0xaa, 0xaa, 0xa9, 0xa9, 0xa8, 0xa8, 0xa7, 0xa7, 0xa7, 0xa6, 0xa6, 0xa5, 0xa5, 0xa4, 0xa4
    .byte 0xa4, 0xa3, 0xa3, 0xa2, 0xa2, 0xa2, 0xa1, 0xa1, 0xa0, 0xa0, 0xa0, 0x9f, 0x9f, 0x9e, 0x9e, 0x9e
    .byte 0x9d, 0x9d, 0x9d, 0x9c, 0x9c, 0x9b, 0x9b, 0x9b, 0x9a, 0x9a, 0x9a, 0x99, 0x99, 0x99, 0x98, 0x98
    .byte 0x98, 0x97, 0x97, 0x96, 0x96, 0x96, 0x95, 0x95, 0x95, 0x94, 0x94, 0x94, 0x93, 0x93, 0x93, 0x92
    .byte 0x92, 0x92, 0x91, 0x91, 0x91, 0x91, 0x90, 0x90, 0x90, 0x8f, 0x8f, 0x8f, 0x8e, 0x8e, 0x8e, 0x8d
    .byte 0x8d, 0x8d, 0x8c, 0x8c, 0x8c, 0x8c, 0x8b, 0x8b, 0x8b, 0x8a, 0x8a, 0x8a, 0x8a, 0x89, 0x89, 0x89
    .byte 0x88, 0x88, 0x88, 0x88, 0x87, 0x87, 0x87, 0x86, 0x86, 0x86, 0x86, 0x85, 0x85, 0x85, 0x85, 0x84
    .byte 0x84, 0x84, 0x83, 0x83, 0x83, 0x83, 0x82, 0x82, 0x82, 0x82, 0x81, 0x81, 0x81, 0x81, 0x80, 0x80
.L_0201a37c:
    movs r1, r12, lsl #31
    orr r1, r1, #0x7f000000
    orr r1, r1, #0xf00000
    mov r0, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a394:
    mvn r6, r12, asr #1
    cmp r6, #0x34
    bgt .L_0201a4e0
    beq .L_0201a4bc
    cmp r6, #0x14
    bge .L_0201a3dc
    rsb r6, r6, #0x13
    mov lr, r0, lsl r6
    rsb r6, r6, #0x14
    mov r0, r5, lsr r6
    rsb r6, r6, #0x20
    orr r0, r0, r4, lsl r6
    rsb r6, r6, #0x20
    mov r4, r4, lsr r6
    orr r1, r4, r12, lsl #31
    mov r12, lr
    mov lr, #0x0
    b .L_0201a40c
.L_0201a3dc:
    rsb r6, r6, #0x33
    mov lr, r1, lsl r6
    mov r1, r12, lsl #31
    rsb r6, r6, #0x20
    orr r12, lr, r0, lsr r6
    rsb r6, r6, #0x20
    mov lr, r0, lsl r6
    mov r5, r5, lsr #21
    orr r5, r5, r4, lsl #11
    rsb r6, r6, #0x1f
    mov r0, r5, lsr r6
    mov r4, #0x0
.L_0201a40c:
    rsbs r2, r2, #0x0
    mul r4, r2, r4
    mov r5, #0x0
    umlal r5, r4, r2, r0
    rsc r3, r3, #0x0
    mla r4, r0, r3, r4
    cmp r4, r12
    cmpeq r5, lr
    ldmeqfd sp!, {r4-r6, lr}
    bxeq lr
    adds r5, r5, r2
    adc r4, r4, r3
    cmp r4, r12
    bmi .L_0201a4b0
    bne .L_0201a454
    cmp r5, lr
    beq .L_0201a4a0
    bcc .L_0201a4b0
.L_0201a454:
    subs r5, r5, r2
    sbc r4, r4, r3
.L_0201a45c:
    adds r5, r5, r5
    adc r4, r4, r4
    adds r5, r5, r2
    adc r4, r4, r3
    adds lr, lr, lr
    adc r12, r12, r12
    cmp r4, r12
    bmi .L_0201a4a0
    ldmnefd sp!, {r4-r6, lr}
    bxne lr
    cmp r5, lr
    bcc .L_0201a4a0
    ldmnefd sp!, {r4-r6, lr}
    bxne lr
    tst r0, #0x1
    ldmeqfd sp!, {r4-r6, lr}
    bxeq lr
.L_0201a4a0:
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a4b0:
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    b .L_0201a45c
.L_0201a4bc:
    rsbs r2, r2, #0x0
    rsc r3, r3, #0x0
    cmp r1, r3
    cmpeq r0, r2
    mov r1, r12, lsl #31
    mov r0, #0x0
    movne r0, #0x1
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a4e0:
    mov r1, r12, lsl #31
    mov r0, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a4f0:
    orrs r5, r0, r1, lsl #1
    beq .L_0201a614
    cmp r12, lr
    beq .L_0201a558
    movs r1, r1, lsl #12
    beq .L_0201a534
    clz r5, r1
    movs r1, r1, lsl r5
    sub r12, r12, r5
    add r5, r12, #0x1f
    mov r1, r1, lsr #11
    orr r1, r1, r0, lsr r5
    rsb r5, r5, #0x20
    mov r0, r0, lsl r5
    mov r12, r12, lsl #1
    orr r12, r12, r4, lsr #31
    b .L_0201a168
.L_0201a534:
    mvn r12, #0x13
    clz r5, r0
    movs r0, r0, lsl r5
    sub r12, r12, r5
    mov r1, r0, lsr #11
    mov r0, r0, lsl #21
    mov r12, r12, lsl #1
    orr r12, r12, r4, lsr #31
    b .L_0201a168
.L_0201a558:
    orrs r5, r0, r1, lsl #12
    bne .L_0201a63c
    bic r5, r3, #0x80000000
    cmp r5, lr, lsl #19
    bcs .L_0201a57c
    and r5, r3, #0x80000000
    eor r1, r5, r1
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a57c:
    orrs r5, r2, r3, lsl #12
    bne .L_0201a65c
    b .L_0201a674
.L_0201a588:
    orrs r5, r2, r3, lsl #1
    beq .L_0201a600
    cmp r4, lr
    beq .L_0201a5e8
    movs r3, r3, lsl #12
    beq .L_0201a5c8
    clz r5, r3
    movs r3, r3, lsl r5
    sub r4, r4, r5
    add r5, r4, #0x1f
    mov r3, r3, lsr #11
    orr r3, r3, r2, lsr r5
    rsb r5, r5, #0x20
    mov r2, r2, lsl r5
    mov r4, r4, lsl #1
    b .L_0201a17c
.L_0201a5c8:
    mvn r4, #0x13
    clz r5, r2
    movs r2, r2, lsl r5
    sub r4, r4, r5
    mov r3, r2, lsr #11
    mov r2, r2, lsl #21
    mov r4, r4, lsl #1
    b .L_0201a17c
.L_0201a5e8:
    orrs r5, r2, r3, lsl #12
    bne .L_0201a65c
    mov r1, r12, lsl #31
    mov r0, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a600:
    mov r1, r12, lsl #31
    orr r1, r1, lr, lsl #19
    mov r0, #0x0
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a614:
    orrs r5, r2, r3, lsl #1
    beq .L_0201a674
    bic r5, r3, #0x80000000
    cmp r5, lr, lsl #19
    cmpeq r2, #0x0
    bhi .L_0201a65c
    eor r1, r1, r3
    and r1, r1, #0x80000000
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a63c:
    tst r1, #0x80000
    beq .L_0201a674
    bic r5, r3, #0x80000000
    cmp r5, lr, lsl #19
    cmpeq r2, #0x0
    bhi .L_0201a65c
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a65c:
    tst r3, #0x80000
    beq .L_0201a674
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a674:
    orr r1, r1, #0x7f000000
    orr r1, r1, #0xf80000
    ldmfd sp!, {r4-r6, lr}
    bx lr
.L_0201a684:
    .word 0x00000ffe
    .size _ddiv, .-_ddiv
