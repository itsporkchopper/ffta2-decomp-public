; MTX_RotZ33_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_RotZ33_
    .type MTX_RotZ33_, @function
    .thumb
MTX_RotZ33_:
    stmia r0!, {r2}
    mov r3, #0x0
    stmia r0!, {r1, r3}
    neg r1, r1
    stmia r0!, {r1, r2}
    mov r1, #0x1
    lsl r1, r1, #12
    str r3, [r0, #0x0]
    str r3, [r0, #0x4]
    str r3, [r0, #0x8]
    str r1, [r0, #0xc]
    bx lr
    .size MTX_RotZ33_, .-MTX_RotZ33_
