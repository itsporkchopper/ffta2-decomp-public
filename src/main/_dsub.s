; _dsub: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern _dadd
    .global _dsub
    .type _dsub, @function
    .arm
_dsub:
    stmfd sp!, {r4, lr}
    eors r12, r1, r3
    eormi r3, r3, #0x80000000
    bmi _dadd + 0x10
    subs r12, r0, r2
    sbcs lr, r1, r3
    bcs .L_020185bc
    eor lr, lr, #0x80000000
    adds r2, r2, r12
    adc r3, r3, lr
    subs r0, r0, r12
    sbc r1, r1, lr
.L_020185bc:
    mov lr, #0x80000000
    mov r12, r1, lsr #20
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    movs r4, r12, lsl #21
    cmnne r4, #0x200000
    beq .L_020187c0
    mov r4, r3, lsr #20
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs lr, r4, lsl #21
    beq .L_02018808
.L_020185f4:
    subs r4, r12, r4
    beq .L_0201869c
    cmp r4, #0x20
    ble .L_02018630
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #0x1
    subs r0, r0, r2
    sbcs r1, r1, #0x0
    bmi .L_02018658
    b .L_02018748
.L_02018630:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #0x1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl .L_02018748
.L_02018658:
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, r12, lsl #20
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
.L_0201869c:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq .L_0201892c
    mov lr, r12, lsl #20
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0x0
    bmi .L_02018724
    bne .L_020186d4
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0x0
    bmi .L_020186f0
.L_020186d4:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub r12, r12, r4
.L_020186f0:
    cmp r12, #0x0
    bgt .L_0201872c
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0x0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    ldmfd sp!, {r4, lr}
    bx lr
.L_02018724:
    cmp r1, #0x0
    subges r12, r12, #0x1
.L_0201872c:
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
.L_02018748:
    mov lr, r12, lsl #20
    and lr, lr, #0x80000000
    bic r12, r12, #0x800
    cmp r1, #0x0
    bne .L_0201876c
    sub r12, r12, #0x20
    movs r1, r0
    mov r0, #0x0
    bmi .L_02018788
.L_0201876c:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub r12, r12, r4
.L_02018788:
    cmp r12, #0x0
    orrgt r12, r12, lr, lsr #20
    bgt .L_02018658
    rsb r12, r12, #0xc
    cmp r12, #0x20
    movge r0, r1
    movge r1, #0x0
    subge r12, r12, #0x20
    rsb r4, r12, #0x20
    mov r0, r0, lsr r12
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr r12
    ldmfd sp!, {r4, lr}
    bx lr
.L_020187c0:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bics r12, r12, #0x800
    beq .L_0201882c
    orrs r4, r0, r1, lsl #1
    bne .L_02018908
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r4, r4, lsl #21
    beq .L_020188f4
    cmn r4, #0x200000
    bne .L_020188f4
    orrs r4, r2, r3, lsl #1
    beq .L_0201891c
    b .L_02018908
.L_02018808:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bic r12, r12, #0x800
    bics r4, r4, #0x800
    beq .L_020188a4
    orrs r4, r2, r3, lsl #1
    bne .L_02018908
    b .L_020188f4
.L_0201882c:
    orrs r4, r0, r1, lsl #1
    beq .L_0201886c
    mov r12, #0x1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r4, r4, lsl #21
    cmnne r4, #0x200000
    mov r4, r4, lsr #21
    orr r4, r4, lr, lsr #20
    beq .L_02018808
    orr r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    b .L_020185f4
.L_0201886c:
    mov r12, r3, lsr #20
    mov r1, r3, lsl #11
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #11
    movs r4, r12, lsl #21
    beq .L_02018898
    cmn r4, #0x200000
    bne .L_020188c0
    orrs r4, r0, r1, lsl #1
    bne .L_0201890c
    b .L_020188f4
.L_02018898:
    orrs r4, r0, r1, lsl #1
    beq .L_0201892c
    b .L_020188c0
.L_020188a4:
    orrs r4, r2, r3, lsl #1
    beq .L_020188d0
    mov r4, #0x1
    bic r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b .L_020185f4
.L_020188c0:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
.L_020188d0:
    cmp r1, #0x0
    subges r12, r12, #0x1
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
.L_020188f4:
    ldr r1, .L_0201893c
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
.L_02018908:
    mov r1, r3
.L_0201890c:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
.L_0201891c:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
.L_0201892c:
    mov r1, #0x0
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
.L_0201893c:
    .word 0x7ff00000
    .size _dsub, .-_dsub
