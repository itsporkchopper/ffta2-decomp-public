; MTX_RotY44_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_RotY44_
    .type MTX_RotY44_, @function
    .thumb
MTX_RotY44_:
    str r2, [r0, #0x0]
    str r2, [r0, #0x28]
    str r1, [r0, #0x20]
    neg r1, r1
    str r1, [r0, #0x8]
    mov r3, #0x1
    mov r1, #0x0
    lsl r3, r3, #12
    mov r2, #0x0
    str r2, [r0, #0x4]
    add r0, #0xc
    stmia r0!, {r1-r3}
    stmia r0!, {r1, r2}
    str r2, [r0, #0x4]
    add r0, #0xc
    stmia r0!, {r1, r2}
    stmia r0!, {r1-r3}
    bx lr
    .size MTX_RotY44_, .-MTX_RotY44_
