; MIi_CpuClearFast: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuClearFast
    .type MIi_CpuClearFast, @function
    .arm
MIi_CpuClearFast:
    stmfd sp!, {r4-r9}
    add r9, r1, r2
    mov r12, r2, lsr #5
    add r12, r1, r12, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
.L_02009484:
    cmp r1, r12
    blt .L_02009490
    b .L_02009494
.L_02009490:
    stmia r1!, {r0, r2-r8}
.L_02009494:
    blt .L_02009484
.L_02009498:
    cmp r1, r9
    blt .L_020094a4
    b .L_020094a8
.L_020094a4:
    stmia r1!, {r0}
.L_020094a8:
    blt .L_02009498
    ldmfd sp!, {r4-r9}
    bx lr
    .size MIi_CpuClearFast, .-MIi_CpuClearFast
