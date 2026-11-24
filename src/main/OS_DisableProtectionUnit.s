; OS_DisableProtectionUnit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_DisableProtectionUnit
    .type OS_DisableProtectionUnit, @function
    .arm
OS_DisableProtectionUnit:
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #0x1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
    .size OS_DisableProtectionUnit, .-OS_DisableProtectionUnit
