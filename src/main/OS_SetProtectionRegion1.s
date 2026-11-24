; OS_SetProtectionRegion1: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_SetProtectionRegion1
    .type OS_SetProtectionRegion1, @function
    .arm
OS_SetProtectionRegion1:
    mcr p15, 0, r0, c6, c1, 0
    bx lr
    .size OS_SetProtectionRegion1, .-OS_SetProtectionRegion1
