; _fflt: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _fflt
    .type _fflt, @function
    .arm
_fflt:
    ands r2, r0, #0x80000000
    rsbmi r0, r0, #0x0
    cmp r0, #0x0
    bxeq lr
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #0x9e
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r3, r1, #0x7f
    andeqs r3, r0, #0x1
    addne r0, r0, #0x1
    bx lr
    .size _fflt, .-_fflt
