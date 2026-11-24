; func_02000d70: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02000d70
    .type func_02000d70, @function
    .arm
func_02000d70:
    stmfd sp!, {r4}
    mov r12, #0x0
    ldmia r0!, {r2-r4}
    stmia r1!, {r2-r4, r12}
    ldmia r0!, {r2-r4}
    stmia r1!, {r2-r4, r12}
    ldmia r0!, {r2-r4}
    stmia r1!, {r2-r4, r12}
    mov r2, #0x1000
    str r12, [r1]
    str r12, [r1, #0x4]
    str r12, [r1, #0x8]
    str r2, [r1, #0xc]
    ldmfd sp!, {r4}
    bx lr
    .size func_02000d70, .-func_02000d70
