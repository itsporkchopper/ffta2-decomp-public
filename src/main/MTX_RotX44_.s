; MTX_RotX44_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_RotX44_
    .type MTX_RotX44_, @function
    .thumb
MTX_RotX44_:
    str r2, [r0, #0x14]
    str r2, [r0, #0x28]
    str r1, [r0, #0x18]
    neg r1, r1
    str r1, [r0, #0x24]
    mov r1, #0x1
    mov r2, #0x0
    lsl r1, r1, #12
    mov r3, #0x0
    stmia r0!, {r1-r3}
    stmia r0!, {r2, r3}
    add r0, #0x8
    stmia r0!, {r2, r3}
    add r0, #0x8
    stmia r0!, {r2, r3}
    stmia r0!, {r2, r3}
    str r1, [r0, #0x0]
    bx lr
    .size MTX_RotX44_, .-MTX_RotX44_
