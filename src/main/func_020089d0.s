; func_020089d0: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern func_020089e0
    .global func_020089d0
    .type func_020089d0, @function
    .arm
func_020089d0:
    stmfd sp!, {r0, lr}
    bl func_020089e0
    ldmfd sp!, {r0, lr}
    bx lr
    .size func_020089d0, .-func_020089d0
