; func_02008b90: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008b90
    .type func_02008b90, @function
    .arm
func_02008b90:
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
    .size func_02008b90, .-func_02008b90
