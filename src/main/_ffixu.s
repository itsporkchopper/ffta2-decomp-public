; _ffixu: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _ffixu
    .type _ffixu, @function
    .arm
_ffixu:
    tst r0, #0x80000000
    bne .L_02019540
    mov r1, #0x9e
    subs r1, r1, r0, lsr #23
    blt .L_02019554
    mov r2, r0, lsl #8
    orr r0, r2, #0x80000000
    mov r0, r0, lsr r1
    bx lr
.L_02019540:
    mov r2, #0xff000000
    cmp r2, r0, lsl #1
    movcs r0, #0x0
    mvncc r0, #0x0
    bx lr
.L_02019554:
    mvn r0, #0x0
    bx lr
    .size _ffixu, .-_ffixu
