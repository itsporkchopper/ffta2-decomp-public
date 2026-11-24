; func_02008b58: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008b58
    .type func_02008b58, @function
    .arm
func_02008b58:
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
    .size func_02008b58, .-func_02008b58
