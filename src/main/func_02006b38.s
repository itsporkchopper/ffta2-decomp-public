; func_02006b38: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global func_02006b38
    .type func_02006b38, @function
    .arm
func_02006b38:
    ldr r3, .L_02006b98
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    bne .L_02006b50
    b .L_02006b54
.L_02006b50:
    mov r0, #0x40
.L_02006b54:
    bne .L_02006b7c
    add r3, r3, #0x4
    ldr r1, [r3]
    clz r2, r1
    cmp r2, #0x20
    ldr r0, .L_02006b9c
    beq .L_02006b74
    b .L_02006b78
.L_02006b74:
    bx lr
.L_02006b78:
    mov r0, #0x60
.L_02006b7c:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, lsr r2
    ldr r2, [r3]
    bic r2, r2, r1
    str r2, [r3]
    bx lr
.L_02006b98:
    .word 0x027fffb0
.L_02006b9c:
    .word 0xfffffffd
    .size func_02006b38, .-func_02006b38
