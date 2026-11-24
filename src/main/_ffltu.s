; _ffltu: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _ffltu
    .type _ffltu, @function
    .arm
_ffltu:
    cmp r0, #0x0
    bxeq lr
    mov r3, #0x9e
    bmi .L_020195c0
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
.L_020195c0:
    ands r2, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r2, #0x80
    bxeq lr
    ands r1, r2, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
    .size _ffltu, .-_ffltu
