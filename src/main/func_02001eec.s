; func_02001eec: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02001eec
    .type func_02001eec, @function
    .arm
func_02001eec:
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    bx lr
    .size func_02001eec, .-func_02001eec
