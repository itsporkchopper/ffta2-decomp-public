; Reset_FillWords: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Reset_FillWords
    .type Reset_FillWords, @function
    .arm
Reset_FillWords:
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
    .size Reset_FillWords, .-Reset_FillWords
