; INITi_CpuClear32: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global INITi_CpuClear32
    .type INITi_CpuClear32, @function
    .arm
INITi_CpuClear32:
    add r12, r1, r2
.L_02000958:
    cmp r1, r12
    blt .L_02000964
    b .L_02000968
.L_02000964:
    stmia r1!, {r0}
.L_02000968:
    blt .L_02000958
    bx lr
    .size INITi_CpuClear32, .-INITi_CpuClear32
