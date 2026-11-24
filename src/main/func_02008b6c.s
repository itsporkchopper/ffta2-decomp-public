; func_02008b6c: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02008b6c
    .type func_02008b6c, @function
    .arm
func_02008b6c:
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
    .size func_02008b6c, .-func_02008b6c
