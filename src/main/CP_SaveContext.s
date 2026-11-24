; CP_SaveContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global CP_SaveContext
    .type CP_SaveContext, @function
    .arm
CP_SaveContext:
    ldr r1, .L_0200d708
    stmfd sp!, {r4}
    ldmia r1, {r2-r4, r12}
    stmia r0!, {r2-r4, r12}
    ldrh r12, [r1, #-0x10]
    add r1, r1, #0x28
    ldmia r1, {r2, r3}
    stmia r0!, {r2, r3}
    and r12, r12, #0x3
    ldrh r2, [r1, #-0x8]
    strh r12, [r0]
    and r2, r2, #0x1
    strh r2, [r0, #0x2]
    ldmfd sp!, {r4}
    bx lr
.L_0200d708:
    .word 0x04000290
    .size CP_SaveContext, .-CP_SaveContext
