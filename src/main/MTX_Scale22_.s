; MTX_Scale22_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Scale22_
    .type MTX_Scale22_, @function
    .thumb
MTX_Scale22_:
    stmia r0!, {r1}
    mov r1, #0x0
    str r2, [r0, #0x8]
    mov r2, #0x0
    stmia r0!, {r1, r2}
    bx lr
    .size MTX_Scale22_, .-MTX_Scale22_
