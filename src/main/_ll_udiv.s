; _ll_udiv: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern func_02019b34
    .extern func_02019f50
    .global _ll_udiv
    .type _ll_udiv, @function
    .global _ull_mod
    .arm
_ll_udiv:
    stmfd sp!, {r4-r7, r11, r12, lr}
    mov r4, #0x0
    b .L_02019d08
_ull_mod:
    stmfd sp!, {r4-r7, r11, r12, lr}
    mov r4, #0x1
.L_02019d08:
    orrs r5, r3, r2
    bne .L_02019d18
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
.L_02019d18:
    orrs r5, r1, r3
    bne func_02019b34 + 0x84
    mov r1, r2
    bl func_02019f50
    cmp r4, #0x0
    movne r0, r1
    mov r1, #0x0
    ldmfd sp!, {r4-r7, r11, r12, lr}
    bx lr
    .size _ll_udiv, .-_ll_udiv
