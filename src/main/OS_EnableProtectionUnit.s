; OS_EnableProtectionUnit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_EnableProtectionUnit
    .type OS_EnableProtectionUnit, @function
    .arm
OS_EnableProtectionUnit:
    mrc p15, 0, r0, c1, c0, 0
    orr r0, r0, #0x1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
    .size OS_EnableProtectionUnit, .-OS_EnableProtectionUnit
