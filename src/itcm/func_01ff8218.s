; func_01ff8218: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern data_027e0000
    .extern func_01ff82e4
    .global func_01ff8218
    .type func_01ff8218, @function
    .arm
func_01ff8218:
    mov r12, #0x4000000
    str r12, [r12, #0x208]
    ldr r1, .L_01ff82c4
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    mov r0, #0x0
    str r0, [r1]
    ldr r1, .L_01ff82c8
.L_01ff8238:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #0x1
    bne .L_01ff8238
    mov r0, #0x100
    strh r0, [r1]
    mov r0, #0x0
    ldr r3, .L_01ff82cc
    ldr r4, [r3]
    ldr r1, .L_01ff82d0
    mov r2, #0x80
    bl func_01ff82e4
    str r4, [r3]
    ldr r1, .L_01ff82d4
    mov r2, #0x18
    bl func_01ff82e4
    ldr r1, .L_01ff82d8
    strh r0, [r1]
    ldr r1, .L_01ff82dc
    mov r2, #0x64
    bl func_01ff82e4
    ldr r1, .L_01ff82c8
.L_01ff8290:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #0x1
    beq .L_01ff8290
    mov r0, #0x0
    strh r0, [r1]
    ldr r3, .L_01ff82e0
    ldr r12, [r3, #0x24]
    mov lr, r12
    ldr r11, .L_01ff82d4
    ldmia r11, {r0-r10}
    mov r11, #0x0
    bx r12
.L_01ff82c4:
    .word data_027e0000
.L_01ff82c8:
    .word 0x04000180
.L_01ff82cc:
    .word 0x027ffd9c
.L_01ff82d0:
    .word 0x027ffd80
.L_01ff82d4:
    .word 0x027fff80
.L_01ff82d8:
    .word 0x027fff98
.L_01ff82dc:
    .word 0x027fff9c
.L_01ff82e0:
    .word 0x027ffe00
    .size func_01ff8218, .-func_01ff8218
