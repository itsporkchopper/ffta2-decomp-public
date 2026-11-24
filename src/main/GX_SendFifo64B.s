; GX_SendFifo64B: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global GX_SendFifo64B
    .type GX_SendFifo64B, @function
    .arm
GX_SendFifo64B:
    stmfd sp!, {r4-r8}
    ldmia r0!, {r2-r8, r12}
    stmia r1, {r2-r8, r12}
    ldmia r0!, {r2-r8, r12}
    stmia r1, {r2-r8, r12}
    ldmfd sp!, {r4-r8}
    bx lr
    .size GX_SendFifo64B, .-GX_SendFifo64B
