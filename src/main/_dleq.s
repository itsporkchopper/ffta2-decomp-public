; _dleq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dleq
    .type _dleq, @function
    .arm
_dleq:
    mov r12, #0x200000
    cmn r12, r1, lsl #1
    bcs .L_02018c7c
    cmn r12, r3, lsl #1
    bcs .L_02018c90
.L_02018c10:
    orrs r12, r3, r1
    bmi .L_02018c44
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #0x1
    movhi r0, #0x0
    bx lr
.L_02018c2c:
    mov r0, #0x0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    orr r12, r12, #0x20000000
    msr cpsr_f, r12
    bx lr
.L_02018c44:
    orr r12, r0, r12, lsl #1
    orrs r12, r12, r2
    moveq r0, #0x1
    bne .L_02018c68
    mrs r12, cpsr
    bic r12, r12, #0x20000000
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bxeq lr
.L_02018c68:
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #0x1
    movhi r0, #0x0
    bx lr
.L_02018c7c:
    bne .L_02018c2c
    cmp r0, #0x0
    bhi .L_02018c2c
    cmn r12, r3, lsl #1
    bcc .L_02018c10
.L_02018c90:
    bne .L_02018c2c
    cmp r2, #0x0
    bhi .L_02018c2c
    b .L_02018c10
    .size _dleq, .-_dleq
