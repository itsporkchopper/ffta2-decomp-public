; func_0200169c: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_0200169c
    .type func_0200169c, @function
    .thumb
func_0200169c:
    stmia r0!, {r2}
    mov r3, #0x0
    stmia r0!, {r1, r3}
    neg r1, r1
    stmia r0!, {r1-r3}
    mov r1, #0x0
    mov r2, #0x0
    mov r3, #0x1
    lsl r3, r3, #12
    stmia r0!, {r1-r3}
    mov r3, #0x0
    stmia r0!, {r1-r3}
    bx lr
    .size func_0200169c, .-func_0200169c
    .short 0x0000 ; original padding after the function
