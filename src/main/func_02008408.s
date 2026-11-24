; func_02008408: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern func_0200841c
    .extern func_020084ac
    .global func_02008408
    .type func_02008408, @function
    .arm
func_02008408:
    stmfd sp!, {r0, lr}
    bl func_0200841c
    bl func_020084ac
    ldmfd sp!, {r0, lr}
    bx lr
    .size func_02008408, .-func_02008408
