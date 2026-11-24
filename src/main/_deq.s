; _deq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _deq
    .type _deq, @function
    .arm
_deq:
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs .L_02018da4
    cmn r12, r3, lsl #1
    bcs .L_02018db8
.L_02018d50:
    orrs r12, r3, r1
    bmi .L_02018d80
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
.L_02018d6c:
    mov r0, #0x0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_02018d80:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0x1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #0x1
    movne r0, #0x0
    bx lr
.L_02018da4:
    bne .L_02018d6c
    cmp r0, #0x0
    bhi .L_02018d6c
    cmn r12, r3, lsl #1
    bcc .L_02018d50
.L_02018db8:
    bne .L_02018d6c
    cmp r2, #0x0
    bhi .L_02018d6c
    b .L_02018d50
    .size _deq, .-_deq
