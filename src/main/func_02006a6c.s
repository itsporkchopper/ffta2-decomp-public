; func_02006a6c: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern func_02006a4c
    .global func_02006a6c
    .type func_02006a6c, @function
    .arm
func_02006a6c:
    ldr r1, .L_02006a74
    bx r1
.L_02006a74:
    .word func_02006a4c
    .size func_02006a6c, .-func_02006a6c
