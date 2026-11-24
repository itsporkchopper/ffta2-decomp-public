; MIi_CpuCopyFast: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuCopyFast
    .type MIi_CpuCopyFast, @function
    .arm
MIi_CpuCopyFast:
    stmfd sp!, {r4-r10}
    add r10, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
.L_020094c4:
    cmp r1, r12
    blt .L_020094d0
    b .L_020094d4
.L_020094d0:
    ldmia r0!, {r2-r9}
.L_020094d4:
    blt .L_020094dc
    b .L_020094e0
.L_020094dc:
    stmia r1!, {r2-r9}
.L_020094e0:
    blt .L_020094c4
.L_020094e4:
    cmp r1, r10
    blt .L_020094f0
    b .L_020094f4
.L_020094f0:
    ldmia r0!, {r2}
.L_020094f4:
    blt .L_020094fc
    b .L_02009500
.L_020094fc:
    stmia r1!, {r2}
.L_02009500:
    blt .L_020094e4
    ldmfd sp!, {r4-r10}
    bx lr
    .size MIi_CpuCopyFast, .-MIi_CpuCopyFast
