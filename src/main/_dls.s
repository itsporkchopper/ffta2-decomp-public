; _dls: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dls
    .type _dls, @function
    .arm
_dls:
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs .L_02018d18
    cmn r12, r3, lsl #1
    bcs .L_02018d2c
.L_02018cb4:
    orrs r12, r3, r1
    bmi .L_02018ce4
    cmp r1, r3
    cmpeq r0, r2
    movcc r0, #0x1
    movcs r0, #0x0
    bx lr
.L_02018cd0:
    mov r0, #0x0
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
.L_02018ce4:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0x0
    bne .L_02018d04
    mrs r12, cpsr
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
.L_02018d04:
    cmp r3, r1
    cmpeq r2, r0
    movcc r0, #0x1
    movcs r0, #0x0
    bx lr
.L_02018d18:
    bne .L_02018cd0
    cmp r0, #0x0
    bhi .L_02018cd0
    cmn r12, r3, lsl #1
    bcc .L_02018cb4
.L_02018d2c:
    bne .L_02018cd0
    cmp r2, #0x0
    bhi .L_02018cd0
    b .L_02018cb4
    .size _dls, .-_dls
