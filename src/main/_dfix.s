; _dfix: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global _dfix
    .type _dfix, @function
    .arm
_dfix:
    bic r3, r1, #0x80000000
    ldr r2, .L_02017f68
    subs r2, r2, r3, lsr #20
    ble .L_02017f5c
    cmp r2, #0x20
    bge .L_02017f54
    mov r3, r1, lsl #11
    orr r3, r3, #0x80000000
    orr r3, r3, r0, lsr #21
    cmp r1, #0x0
    mov r0, r3, lsr r2
    rsbmi r0, r0, #0x0
    bx lr
.L_02017f54:
    mov r0, #0x0
    bx lr
.L_02017f5c:
    mvn r0, r1, asr #31
    add r0, r0, #0x80000000
    bx lr
.L_02017f68:
    .word 0x0000041e
    .size _dfix, .-_dfix
