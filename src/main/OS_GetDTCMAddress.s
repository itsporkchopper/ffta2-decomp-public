; OS_GetDTCMAddress: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_GetDTCMAddress
    .type OS_GetDTCMAddress, @function
    .arm
OS_GetDTCMAddress:
    mrc p15, 0, r0, c9, c1, 0
    ldr r1, .L_020082cc
    and r0, r0, r1
    bx lr
.L_020082cc:
    .word 0xfffff000
    .size OS_GetDTCMAddress, .-OS_GetDTCMAddress
