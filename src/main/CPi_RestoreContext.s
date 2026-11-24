; CPi_RestoreContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global CPi_RestoreContext
    .type CPi_RestoreContext, @function
    .arm
CPi_RestoreContext:
    stmfd sp!, {r4}
    ldr r1, .L_0200d744
    ldmia r0, {r2-r4, r12}
    stmia r1, {r2-r4, r12}
    ldrh r2, [r0, #0x18]
    ldrh r3, [r0, #0x1a]
    strh r2, [r1, #-0x10]
    strh r3, [r1, #0x20]
    add r0, r0, #0x10
    add r1, r1, #0x28
    ldmia r0, {r2, r3}
    stmia r1, {r2, r3}
    ldmfd sp!, {r4}
    bx lr
.L_0200d744:
    .word 0x04000290
    .size CPi_RestoreContext, .-CPi_RestoreContext
