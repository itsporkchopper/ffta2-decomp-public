; MIi_CpuCopy16: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuCopy16
    .type MIi_CpuCopy16, @function
    .arm
MIi_CpuCopy16:
    mov r12, #0x0
.L_020093e4:
    cmp r12, r2
    blt .L_020093f0
    b .L_020093f4
.L_020093f0:
    ldrh r3, [r0, r12]
.L_020093f4:
    blt .L_020093fc
    b .L_02009400
.L_020093fc:
    strh r3, [r1, r12]
.L_02009400:
    blt .L_02009408
    b .L_0200940c
.L_02009408:
    add r12, r12, #0x2
.L_0200940c:
    blt .L_020093e4
    bx lr
    .size MIi_CpuCopy16, .-MIi_CpuCopy16
