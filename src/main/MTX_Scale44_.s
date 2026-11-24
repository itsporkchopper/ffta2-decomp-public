; MTX_Scale44_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Scale44_
    .type MTX_Scale44_, @function
    .thumb
MTX_Scale44_:
    stmia r0!, {r1}
    mov r1, #0x0
    str r2, [r0, #0x10]
    mov r2, #0x0
    stmia r0!, {r1, r2}
    stmia r0!, {r1, r2}
    add r0, r0, #4
    stmia r0!, {r1, r2}
    stmia r0!, {r1-r3}
    stmia r0!, {r1, r2}
    mov r3, #0x1
    lsl r3, r3, #12
    stmia r0!, {r1, r2}
    str r3, [r0, #0x0]
    bx lr
    .size MTX_Scale44_, .-MTX_Scale44_
    .short 0x0000 ; original padding after the function
