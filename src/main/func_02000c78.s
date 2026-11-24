; func_02000c78: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02000c78
    .type func_02000c78, @function
    .arm
func_02000c78:
    mov r1, #0x0
    mov r2, #0x1000
    mov r3, #0x0
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
    .size func_02000c78, .-func_02000c78
