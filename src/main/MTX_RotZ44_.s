; MTX_RotZ44_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_RotZ44_
    .type MTX_RotZ44_, @function
    .thumb
MTX_RotZ44_:
    str r2, [r0, #0x0]
    str r2, [r0, #0x14]
    str r1, [r0, #0x4]
    neg r1, r1
    str r1, [r0, #0x10]
    mov r3, #0x1
    mov r1, #0x0
    lsl r3, r3, #12
    mov r2, #0x0
    add r0, #0x8
    stmia r0!, {r1, r2}
    add r0, #0x8
    stmia r0!, {r1, r2}
    stmia r0!, {r1-r3}
    stmia r0!, {r1, r2}
    stmia r0!, {r1-r3}
    bx lr
    .size MTX_RotZ44_, .-MTX_RotZ44_
    .short 0x0000 ; original padding after the function
