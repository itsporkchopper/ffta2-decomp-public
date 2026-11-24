; _ffix: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _ffix
    .type _ffix, @function
    .arm
_ffix:
    bic r1, r0, #0x80000000
    mov r2, #0x9e
    subs r2, r2, r1, lsr #23
    ble .L_02019510
    mov r1, r1, lsl #8
    orr r1, r1, #0x80000000
    cmp r0, #0x0
    mov r0, r1, lsr r2
    rsbmi r0, r0, #0x0
    bx lr
.L_02019510:
    mvn r0, r0, asr #31
    add r0, r0, #0x80000000
    bx lr
    .size _ffix, .-_ffix
