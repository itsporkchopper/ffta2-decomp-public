; _dadd: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern _dsub
    .global _dadd
    .type _dadd, @function
    .arm
_dadd:
    stmfd sp!, {r4, lr}
    eors r12, r1, r3
    eormi r3, r3, #0x80000000
    bmi _dsub + 0x10
    subs r12, r0, r2
    sbcs lr, r1, r3
    bcs .L_02017b30
    adds r2, r2, r12
    adc r3, r3, lr
    subs r0, r0, r12
    sbc r1, r1, lr
.L_02017b30:
    mov lr, #0x80000000
    mov r12, r1, lsr #20
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #11
    movs r4, r12, lsl #21
    cmnne r4, #0x200000
    beq .L_02017c2c
    mov r4, r3, lsr #20
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs lr, r4, lsl #21
    beq .L_02017c74
.L_02017b68:
    subs r4, r12, r4
    beq .L_02017bc0
    cmp r4, #0x20
    ble .L_02017ba4
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #0x1
    adds r0, r0, r2
    adcs r1, r1, #0x0
    bcc .L_02017be8
    b .L_02017bcc
.L_02017ba4:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #0x1
.L_02017bc0:
    adds r0, r0, r2
    adcs r1, r1, r3
    bcc .L_02017be8
.L_02017bcc:
    add r12, r12, #0x1
    and r4, r0, #0x1
    movs r1, r1, rrx
    orr r0, r4, r0, rrx
    mov lr, r12, lsl #21
    cmn lr, #0x200000
    beq .L_02017df8
.L_02017be8:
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
.L_02017c2c:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bics r12, r12, #0x800
    beq .L_02017c98
    orrs r4, r0, r1, lsl #1
    bne .L_02017dd4
    mov r4, r3, lsr #20
    mov r3, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #11
    movs r4, r4, lsl #21
    beq .L_02017dc0
    cmn r4, #0x200000
    bne .L_02017dc0
    orrs r4, r2, r3, lsl #1
    beq .L_02017dc0
    b .L_02017dd4
.L_02017c74:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bic r12, r12, #0x800
    bics r4, r4, #0x800
    beq .L_02017d04
    orrs r4, r2, r3, lsl #1
    bne .L_02017dd4
    b .L_02017dc0
.L_02017c98:
    orrs r4, r0, r1, lsl #1
    beq .L_02017cd8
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
    beq .L_02017c74
    orr r3, r3, #0x80000000
    orr r12, r12, lr, lsr #20
    b .L_02017b68
.L_02017cd8:
    mov r12, r3, lsr #20
    mov r1, r3, lsl #11
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #11
    movs r4, r12, lsl #21
    beq .L_02017d8c
    cmn r4, #0x200000
    bne .L_02017d8c
    orrs r4, r0, r1, lsl #1
    beq .L_02017dc0
    b .L_02017dd8
.L_02017d04:
    orrs r4, r2, r3, lsl #1
    beq .L_02017d9c
    mov r4, #0x1
    bic r3, r3, #0x80000000
    cmp r1, #0x0
    bpl .L_02017d28
    orr r12, r12, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b .L_02017b68
.L_02017d28:
    adds r0, r0, r2
    adcs r1, r1, r3
    bcc .L_02017d48
    add r12, r12, #0x1
    and r4, r0, #0x1
    movs r1, r1, rrx
    mov r0, r0, rrx
    orr r0, r0, r4
.L_02017d48:
    cmp r1, #0x0
    subges r12, r12, #0x1
    movs r2, r0, lsl #21
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
.L_02017d8c:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
.L_02017d9c:
    cmp r1, #0x0
    subges r12, r12, #0x1
    mov r0, r0, lsr #11
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, r12, lsl #20
    ldmfd sp!, {r4, lr}
    bx lr
.L_02017dc0:
    ldr r1, .L_02017e18
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
.L_02017dd4:
    mov r1, r3
.L_02017dd8:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
.L_02017df8:
    cmp r12, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    ldr r1, .L_02017e18
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
.L_02017e18:
    .word 0x7ff00000
    .size _dadd, .-_dadd
