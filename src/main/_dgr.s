; _dgr: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dgr
    .type _dgr, @function
    .arm
_dgr:
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs .L_02018bd8
    cmn r12, r3, lsl #1
    bcs .L_02018bec
.L_02018b78:
    orrs r12, r3, r1
    bmi .L_02018ba8
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #0x1
    movls r0, #0x0
    bx lr
.L_02018b94:
    mov r0, #0x0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
.L_02018ba8:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0x0
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    msr cpsr_f, r12
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #0x1
    movls r0, #0x0
    bx lr
.L_02018bd8:
    bne .L_02018b94
    cmp r0, #0x0
    bhi .L_02018b94
    cmn r12, r3, lsl #1
    bcc .L_02018b78
.L_02018bec:
    bne .L_02018b94
    cmp r2, #0x0
    bhi .L_02018b94
    b .L_02018b78
    .size _dgr, .-_dgr
