; func_02019b34: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern _s32_div_f
    .global func_02019b34
    .type func_02019b34, @function
    .global _ll_sdiv
    .arm
func_02019b34:
    stmfd sp!, {r4-r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #0x1
    b .L_02019b54
_ll_sdiv:
    stmfd sp!, {r4-r7, r11, r12, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
.L_02019b54:
    orrs r5, r3, r2
    bne .L_02019b64
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
.L_02019b64:
    mov r5, r0, lsr #31
    add r5, r5, r1
    mov r6, r2, lsr #31
    add r6, r6, r3
    orrs r6, r5, r6
    bne .L_02019b98
    mov r1, r2
    bl _s32_div_f
    ands r4, r4, #0x1
    movne r0, r1
    mov r1, r0, asr #31
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
.L_02019b98:
    cmp r1, #0x0
    bge .L_02019ba8
    rsbs r0, r0, #0x0
    rsc r1, r1, #0x0
.L_02019ba8:
    cmp r3, #0x0
    bge .L_02019bb8
    rsbs r2, r2, #0x0
    rsc r3, r3, #0x0
.L_02019bb8:
    orrs r5, r1, r0
    beq .L_02019cdc
    mov r5, #0x0
    mov r6, #0x1
    cmp r3, #0x0
    bmi .L_02019be4
.L_02019bd0:
    add r5, r5, #0x1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl .L_02019bd0
    add r6, r6, r5
.L_02019be4:
    cmp r1, #0x0
    blt .L_02019c04
.L_02019bec:
    cmp r6, #0x1
    beq .L_02019c04
    sub r6, r6, #0x1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl .L_02019bec
.L_02019c04:
    mov r7, #0x0
    mov r12, #0x0
    mov r11, #0x0
    b .L_02019c2c
.L_02019c14:
    orr r12, r12, #0x1
    subs r6, r6, #0x1
    beq .L_02019c84
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
.L_02019c2c:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0x0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0x0
    bge .L_02019c14
.L_02019c48:
    subs r6, r6, #0x1
    beq .L_02019c7c
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0x0
    adds r12, r12, r12
    adc r11, r11, r11
    cmp r7, #0x0
    bge .L_02019c14
    b .L_02019c48
.L_02019c7c:
    adds r0, r0, r2
    adc r1, r1, r3
.L_02019c84:
    ands r7, r4, #0x1
    moveq r0, r12
    moveq r1, r11
    beq .L_02019cbc
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge .L_02019ce0
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b .L_02019cbc
    mov r0, r1, lsr r7
    mov r1, #0x0
.L_02019cbc:
    cmp r4, #0x0
    blt .L_02019ccc
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
.L_02019ccc:
    rsbs r0, r0, #0x0
    rsc r1, r1, #0x0
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
.L_02019cdc:
    mov r0, #0x0
.L_02019ce0:
    mov r1, #0x0
    cmp r4, #0x0
    blt .L_02019ccc
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
    .size func_02019b34, .-func_02019b34
