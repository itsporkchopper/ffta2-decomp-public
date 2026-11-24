; _dneq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dneq
    .type _dneq, @function
    .arm
_dneq:
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs .L_02018e30
    cmn r12, r3, lsl #1
    bcs .L_02018e44
.L_02018ddc:
    orrs r12, r3, r1
    bmi .L_02018e0c
    cmp r1, r3
    cmpeq r0, r2
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
.L_02018df8:
    mov r0, #0x1
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_02018e0c:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0x0
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movne r0, #0x1
    moveq r0, #0x0
    bx lr
.L_02018e30:
    bne .L_02018df8
    cmp r0, #0x0
    bhi .L_02018df8
    cmn r12, r3, lsl #1
    bcc .L_02018ddc
.L_02018e44:
    bne .L_02018df8
    cmp r2, #0x0
    bhi .L_02018df8
    b .L_02018ddc
    .size _dneq, .-_dneq
