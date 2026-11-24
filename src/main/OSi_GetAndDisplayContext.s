; OSi_GetAndDisplayContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern OSi_SetExContext
    .extern OSi_DisplayExContext
    .global OSi_GetAndDisplayContext
    .type OSi_GetAndDisplayContext, @function
    .arm
OSi_GetAndDisplayContext:
    stmfd sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmfd sp!, {r0, lr}
    bx lr
    .size OSi_GetAndDisplayContext, .-OSi_GetAndDisplayContext
