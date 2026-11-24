; OSi_DisplayExContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsExceptionState
    .extern gOsUserExceptionArgument
    .extern gOsUserExceptionHandler
    .extern gOsExceptionContext
    .extern OS_EnableProtectionUnit
    .extern OS_DisableProtectionUnit
    .global OSi_DisplayExContext
    .type OSi_DisplayExContext, @function
    .arm
OSi_DisplayExContext:
    stmfd sp!, {r3, lr}
    ldr r0, .L_02008510
    ldr r0, [r0, #0x8]
    cmp r0, #0x0
    ldmeqfd sp!, {r3, pc}
    mrs r2, cpsr
    mov r0, sp
    ldr r1, .L_02008514
    msr cpsr_fsxc, r1
    mov r1, sp
    mov sp, r0
    stmfd sp!, {r1, r2}
    bl OS_EnableProtectionUnit
    ldr r0, .L_02008518
    ldr r1, .L_0200851c
    ldr r1, [r1]
    ldr r12, .L_02008520
    ldr r12, [r12]
    ldr lr, .L_02008524
    bx r12
.L_020084fc:
    bl OS_DisableProtectionUnit
    ldmfd sp!, {r1, r2}
    mov sp, r1
    msr cpsr_fsxc, r2
    ldmfd sp!, {r3, pc}
.L_02008510:
    .word gOsExceptionState
.L_02008514:
    .word 0x0000009f
.L_02008518:
    .word gOsExceptionContext
.L_0200851c:
    .word gOsUserExceptionArgument
.L_02008520:
    .word gOsUserExceptionHandler
.L_02008524:
    .word 0x020084fc ; .L_020084fc
    .size OSi_DisplayExContext, .-OSi_DisplayExContext
