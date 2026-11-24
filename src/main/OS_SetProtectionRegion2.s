; OS_SetProtectionRegion2: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_SetProtectionRegion2
    .type OS_SetProtectionRegion2, @function
    .arm
OS_SetProtectionRegion2:
    mcr p15, 0, r0, c6, c2, 0
    bx lr
    .size OS_SetProtectionRegion2, .-OS_SetProtectionRegion2
