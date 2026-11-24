; MIi_CpuCopy32: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuCopy32
    .type MIi_CpuCopy32, @function
    .arm
MIi_CpuCopy32:
    add r12, r1, r2
.L_02009434:
    cmp r1, r12
    blt .L_02009440
    b .L_02009444
.L_02009440:
    ldmia r0!, {r2}
.L_02009444:
    blt .L_0200944c
    b .L_02009450
.L_0200944c:
    stmia r1!, {r2}
.L_02009450:
    blt .L_02009434
    bx lr
    .size MIi_CpuCopy32, .-MIi_CpuCopy32
