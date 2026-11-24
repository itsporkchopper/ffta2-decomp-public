; func_02018038: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02018038
    .type func_02018038, @function
    .arm
func_02018038:
    cmp r0, #0x0
    mov r1, #0x0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    bmi .L_0201805c
    clz r12, r0
    movs r0, r0, lsl r12
    sub r3, r3, r12
.L_0201805c:
    mov r1, r0
    mov r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr
    .size func_02018038, .-func_02018038
