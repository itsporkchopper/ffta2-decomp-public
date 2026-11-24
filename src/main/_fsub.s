; _fsub: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern _fadd
    .global _fsub
    .type _fsub, @function
    .arm
_fsub:
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi _fadd + 0xc
    subs r12, r0, r1
    eorcc r12, r12, #0x80000000
    subcc r0, r0, r12
    addcc r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #23
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq .L_020199e4
    mov r12, r1, lsr #23
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq .L_02019a24
.L_02019900:
    subs r12, r3, r12
    beq .L_02019948
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #0x1
    subs r0, r0, r1
    bpl .L_0201998c
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_02019948:
    subs r0, r0, r1
    beq .L_02019af0
    mov r2, r3, lsl #23
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0x0
    bgt .L_0201997c
    rsb r3, r3, #0x9
    orr r0, r2, r0, lsr r3
    bx lr
.L_0201997c:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_0201998c:
    mov r2, r3, lsl #23
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
    cmp r3, #0x0
    bgt .L_020199b8
    rsb r3, r3, #0x9
    orr r0, r2, r0, lsr r3
    bx lr
.L_020199b8:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_020199e4:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    ands r3, r3, #0xff
    beq .L_02019a4c
    movs r0, r0, lsl #1
    bne .L_02019b24
    mov r12, r1, lsr #23
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq .L_02019b18
    cmp r12, #0xff
    blt .L_02019b18
    cmp r1, #0x0
    beq .L_02019b2c
    b .L_02019b24
.L_02019a24:
    cmp r12, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq .L_02019ab4
.L_02019a3c:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne .L_02019b24
    b .L_02019b18
.L_02019a4c:
    movs r0, r0, lsl #1
    beq .L_02019a84
    mov r0, r0, lsr #1
    mov r3, #0x1
    mov r12, r1, lsr #23
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq .L_02019ab4
    cmp r12, #0xff
    beq .L_02019a3c
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b .L_02019900
.L_02019a84:
    mov r3, r1, lsr #23
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq .L_02019aa8
    cmp r2, #0xff
    blt .L_02019ad0
    cmp r0, #0x0
    bne .L_02019b10
    b .L_02019b18
.L_02019aa8:
    cmp r0, #0x0
    beq .L_02019af0
    b .L_02019ad0
.L_02019ab4:
    movs r1, r1, lsl #1
    beq .L_02019ad8
    mov r1, r1, lsr #1
    mov r12, #0x1
    orr r12, r12, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b .L_02019900
.L_02019ad0:
    mov r0, r1
    bx lr
.L_02019ad8:
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_02019af0:
    mov r0, #0x0
    bx lr
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_02019b10:
    mvn r0, #0x80000000
    bx lr
.L_02019b18:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_02019b24:
    mvn r0, #0x80000000
    bx lr
.L_02019b2c:
    mvn r0, #0x80000000
    bx lr
    .size _fsub, .-_fsub
