; OSi_SetExContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsExceptionContext
    .global OSi_SetExContext
    .type OSi_SetExContext, @function
    .arm
OSi_SetExContext:
    ldr r1, .L_020084a8
    mrs r2, cpsr
    str r2, [r1, #0x74]
    str r0, [r1, #0x6c]
    ldr r0, [r12]
    str r0, [r1, #0x4]
    ldr r0, [r12, #0x4]
    str r0, [r1, #0x8]
    ldr r0, [r12, #0x8]
    str r0, [r1, #0xc]
    ldr r0, [r12, #0xc]
    str r0, [r1, #0x10]
    ldr r2, [r12, #0x10]
    bic r2, r2, #0x1
    add r0, r1, #0x14
    stmia r0, {r4-r11}
    str r12, [r1, #0x70]
    ldr r0, [r2]
    str r0, [r1, #0x64]
    ldr r3, [r2, #0x4]
    str r3, [r1]
    ldr r0, [r2, #0x8]
    str r0, [r1, #0x34]
    ldr r0, [r2, #0xc]
    str r0, [r1, #0x40]
    mrs r0, cpsr
    orr r3, r3, #0x80
    bic r3, r3, #0x20
    msr cpsr_fsxc, r3
    str sp, [r1, #0x38]
    str lr, [r1, #0x3c]
    mrs r2, spsr
    str r2, [r1, #0x7c]
    msr cpsr_fsxc, r0
    bx lr
.L_020084a8:
    .word gOsExceptionContext
    .size OSi_SetExContext, .-OSi_SetExContext
