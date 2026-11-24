; MTX_Identity33_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Identity33_
    .type MTX_Identity33_, @function
    .arm
MTX_Identity33_:
    mov r2, #0x1000
    str r2, [r0, #0x20]
    mov r3, #0x0
    stmia r0!, {r2, r3}
    mov r1, #0x0
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    bx lr
    .size MTX_Identity33_, .-MTX_Identity33_
