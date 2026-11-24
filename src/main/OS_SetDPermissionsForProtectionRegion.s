; OS_SetDPermissionsForProtectionRegion: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_SetDPermissionsForProtectionRegion
    .type OS_SetDPermissionsForProtectionRegion, @function
    .arm
OS_SetDPermissionsForProtectionRegion:
    mrc p15, 0, r2, c5, c0, 2
    bic r2, r2, r0
    orr r2, r2, r1
    mcr p15, 0, r2, c5, c0, 2
    bx lr
    .size OS_SetDPermissionsForProtectionRegion, .-OS_SetDPermissionsForProtectionRegion
