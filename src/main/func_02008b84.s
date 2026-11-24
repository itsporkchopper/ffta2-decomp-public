; func_02008b84: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008b84
    .type func_02008b84, @function
    .arm
func_02008b84:
    mrs r0, cpsr
    and r0, r0, #0x80
    bx lr
    .size func_02008b84, .-func_02008b84
