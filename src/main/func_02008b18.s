; func_02008b18: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008b18
    .type func_02008b18, @function
    .arm
func_02008b18:
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
    .size func_02008b18, .-func_02008b18
