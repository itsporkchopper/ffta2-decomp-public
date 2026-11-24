; MIi_CpuClear32: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuClear32
    .type MIi_CpuClear32, @function
    .arm
MIi_CpuClear32:
    add r12, r1, r2
.L_02009418:
    cmp r1, r12
    blt .L_02009424
    b .L_02009428
.L_02009424:
    stmia r1!, {r0}
.L_02009428:
    blt .L_02009418
    bx lr
    .size MIi_CpuClear32, .-MIi_CpuClear32
