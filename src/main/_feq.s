; _feq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _feq
    .type _feq, @function
    .arm
_feq:
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    bcc .L_02019024
    cmp r3, r1, lsl #1
    bcc .L_02019024
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #0x1
    bne .L_02019004
    mrs r12, cpsr
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_02019004:
    cmp r0, r1
    moveq r0, #0x1
    movne r0, #0x0
    mrs r12, cpsr
    orreq r12, r12, #0x40000000
    bicne r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_02019024:
    mov r0, #0x0
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
    .size _feq, .-_feq
