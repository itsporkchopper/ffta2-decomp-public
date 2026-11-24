; _fadd: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern _fsub
    .global _fadd
    .type _fadd, @function
    .arm
_fadd:
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi _fsub + 0xc
    subs r12, r0, r1
    subcc r0, r0, r12
    addcc r1, r1, r12
    mov r2, #0x80000000
    mov r3, r0, lsr #23
    orr r0, r2, r0, lsl #8
    ands r12, r3, #0xff
    cmpne r12, #0xff
    beq .L_020189e0
    mov r12, r1, lsr #23
    orr r1, r2, r1, lsl #8
    ands r2, r12, #0xff
    beq .L_02018a20
.L_02018980:
    subs r12, r3, r12
    beq .L_02018998
    rsb r2, r12, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr r12
    orrne r1, r1, #0x1
.L_02018998:
    adds r0, r0, r1
    bcc .L_020189b8
    and r1, r0, #0x1
    orr r0, r1, r0, rrx
    add r3, r3, #0x1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq .L_02018b28
.L_020189b8:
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
.L_020189e0:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    ands r3, r3, #0xff
    beq .L_02018a44
    movs r0, r0, lsl #1
    bne .L_02018b54
    mov r12, r1, lsr #23
    mov r1, r1, lsl #9
    ands r12, r12, #0xff
    beq .L_02018b48
    cmp r12, #0xff
    blt .L_02018b48
    cmp r1, #0x0
    beq .L_02018b48
    b .L_02018b54
.L_02018a20:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    and r3, r3, #0xff
    ands r12, r12, #0xff
    beq .L_02018aa0
.L_02018a38:
    movs r1, r1, lsl #1
    bne .L_02018b54
    b .L_02018b48
.L_02018a44:
    movs r0, r0, lsl #1
    beq .L_02018a7c
    mov r3, #0x1
    mov r0, r0, lsr #1
    mov r12, r1, lsr #23
    mov r1, r1, lsl #8
    ands r12, r12, #0xff
    beq .L_02018aa0
    cmp r12, #0xff
    beq .L_02018a38
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    b .L_02018980
.L_02018a7c:
    mov r3, r1, lsr #23
    mov r0, r1, lsl #9
    ands r3, r3, #0xff
    beq .L_02018b08
    cmp r3, #0xff
    blt .L_02018b08
    cmp r0, #0x0
    beq .L_02018b48
    b .L_02018b40
.L_02018aa0:
    movs r1, r1, lsl #1
    beq .L_02018b10
    mov r1, r1, lsr #1
    mov r12, #0x1
    orr r3, r3, r2, lsr #23
    orr r12, r12, r2, lsr #23
    cmp r0, #0x0
    bmi .L_02018980
    adds r0, r0, r1
    bcc .L_02018ad4
    and r1, r0, #0x1
    orr r0, r1, r0, rrx
    add r12, r12, #0x1
.L_02018ad4:
    cmp r0, #0x0
    subge r12, r12, #0x1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r12, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
.L_02018b08:
    mov r0, r1
    bx lr
.L_02018b10:
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L_02018b28:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_02018b40:
    mvn r0, #0x80000000
    bx lr
.L_02018b48:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
.L_02018b54:
    mvn r0, #0x80000000
    bx lr
    .size _fadd, .-_fadd
