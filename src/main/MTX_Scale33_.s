; MTX_Scale33_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Scale33_
    .type MTX_Scale33_, @function
    .thumb
MTX_Scale33_:
    stmia r0!, {r1}
    mov r1, #0x0
    str r3, [r0, #0x1c]
    mov r3, #0x0
    stmia r0!, {r1, r3}
    stmia r0!, {r1-r3}
    mov r2, #0x0
    stmia r0!, {r1, r3}
    bx lr
    .size MTX_Scale33_, .-MTX_Scale33_
    .short 0x0000 ; original padding after the function
