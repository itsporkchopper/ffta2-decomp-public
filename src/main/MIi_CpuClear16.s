; MIi_CpuClear16: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MIi_CpuClear16
    .type MIi_CpuClear16, @function
    .arm
MIi_CpuClear16:
    mov r3, #0x0
.L_020093bc:
    cmp r3, r2
    blt .L_020093c8
    b .L_020093cc
.L_020093c8:
    strh r0, [r1, r3]
.L_020093cc:
    blt .L_020093d4
    b .L_020093d8
.L_020093d4:
    add r3, r3, #0x2
.L_020093d8:
    blt .L_020093bc
    bx lr
    .size MIi_CpuClear16, .-MIi_CpuClear16
