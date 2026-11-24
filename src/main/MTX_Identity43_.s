; MTX_Identity43_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Identity43_
    .type MTX_Identity43_, @function
    .arm
MTX_Identity43_:
    mov r2, #0x1000
    mov r3, #0x0
    stmia r0!, {r2, r3}
    mov r1, #0x0
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r3}
    bx lr
    .size MTX_Identity43_, .-MTX_Identity43_
