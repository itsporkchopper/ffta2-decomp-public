; func_02000d4c: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02000d4c
    .type func_02000d4c, @function
    .arm
func_02000d4c:
    mov r2, #0x1000
    str r2, [r0, #0x20]
    mov r3, #0x0
    stmia r0!, {r2, r3}
    mov r1, #0x0
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    bx lr
    .size func_02000d4c, .-func_02000d4c
