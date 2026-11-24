; MTX_Identity22_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Identity22_
    .type MTX_Identity22_, @function
    .arm
MTX_Identity22_:
    mov r1, #0x0
    mov r2, #0x1000
    mov r3, #0x0
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
    .size MTX_Identity22_, .-MTX_Identity22_
