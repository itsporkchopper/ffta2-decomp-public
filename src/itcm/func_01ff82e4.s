; func_01ff82e4: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_01ff82e4
    .type func_01ff82e4, @function
    .arm
func_01ff82e4:
    add r12, r1, r2
.L_01ff82e8:
    cmp r1, r12
    blt .L_01ff82f4
    b .L_01ff82f8
.L_01ff82f4:
    stmia r1!, {r0}
.L_01ff82f8:
    blt .L_01ff82e8
    bx lr
    .size func_01ff82e4, .-func_01ff82e4
