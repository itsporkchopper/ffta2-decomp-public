; OS_UnlockCartridgeAlias: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern OS_UnlockCartridge
    .global OS_UnlockCartridgeAlias
    .type OS_UnlockCartridgeAlias, @function
    .arm
OS_UnlockCartridgeAlias:
    ldr r1, .L_02006a74
    bx r1
.L_02006a74:
    .word OS_UnlockCartridge
    .size OS_UnlockCartridgeAlias, .-OS_UnlockCartridgeAlias
