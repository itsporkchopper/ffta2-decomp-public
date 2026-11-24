; _fneq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _fneq
    .type _fneq, @function
    .arm
_fneq:
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    bcc .L_0201908c
    cmp r3, r1, lsl #1
    bcc .L_0201908c
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #0x0
    bne .L_0201906c
    mrs r12, cpsr
    orr r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_0201906c:
    cmp r0, r1
    movne r0, #0x1
    moveq r0, #0x0
    mrs r12, cpsr
    bicne r12, r12, #0x40000000
    orreq r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
.L_0201908c:
    mov r0, #0x1
    mrs r12, cpsr
    bic r12, r12, #0x40000000
    msr cpsr_f, r12
    bx lr
    .size _fneq, .-_fneq
