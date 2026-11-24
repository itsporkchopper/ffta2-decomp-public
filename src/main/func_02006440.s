; func_02006440: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02006440
    .type func_02006440, @function
    .arm
func_02006440:
    stmfd sp!, {r4-r8}
    ldmia r0!, {r2-r8, r12}
    stmia r1, {r2-r8, r12}
    ldmia r0!, {r2-r8, r12}
    stmia r1, {r2-r8, r12}
    ldmfd sp!, {r4-r8}
    bx lr
    .size func_02006440, .-func_02006440
