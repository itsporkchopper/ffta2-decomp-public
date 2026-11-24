; OS_LoadContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern CPi_RestoreContext
    .global OS_LoadContext
    .type OS_LoadContext, @function
    .arm
OS_LoadContext:
    stmfd sp!, {r0, lr}
    add r0, r0, #0x48
    ldr r1, .L_0200773c
    blx r1
    ldmfd sp!, {r0, lr}
    mrs r1, cpsr
    bic r1, r1, #0x1f
    orr r1, r1, #0xd3
    msr cpsr_c, r1
    ldr r1, [r0], #0x4
    msr spsr_fsxc, r1
    ldr sp, [r0, #0x40]
    ldr lr, [r0, #0x3c]
    ldmia r0, {r0-r12, sp, lr}^
    mov r0, r0
    subs pc, lr, #0x4
.L_0200773c:
    .word CPi_RestoreContext
    .size OS_LoadContext, .-OS_LoadContext
