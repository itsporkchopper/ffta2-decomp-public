; MI_UncompressHuffman: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_UncompressHuffman
    .type MI_UncompressHuffman, @function
    .arm
MI_UncompressHuffman:
    stmfd sp!, {r4-r11, lr}
    sub sp, sp, #0x4
    add r2, r0, #0x4
    add r7, r2, #0x1
    ldrb r10, [r0]
    and r4, r10, #0xf
    mov r3, #0x0
    mov lr, #0x0
    and r10, r4, #0x7
    add r11, r10, #0x4
    str r11, [sp]
    ldr r10, [r0]
    mov r12, r10, lsr #8
    ldrb r10, [r2]
    add r10, r10, #0x1
    add r0, r2, r10, lsl #1
    mov r2, r7
.L_020098b8:
    cmp r12, #0x0
    ble .L_02009960
    mov r8, #0x20
    ldr r5, [r0], #0x4
.L_020098c8:
    subs r8, r8, #0x1
    blt .L_020098b8
    mov r10, #0x1
    and r9, r10, r5, lsr #31
    ldrb r6, [r2]
    mov r6, r6, lsl r9
    mov r10, r2, lsr #1
    mov r10, r10, lsl #1
    ldrb r11, [r2]
    and r11, r11, #0x3f
    add r11, r11, #0x1
    add r10, r10, r11, lsl #1
    add r2, r10, r9
    tst r6, #0x80
    beq .L_02009948
    mov r3, r3, lsr r4
    ldrb r10, [r2]
    rsb r11, r4, #0x20
    orr r3, r3, r10, lsl r11
    mov r2, r7
    add lr, lr, #0x1
    ldr r11, [sp]
    cmp lr, r11
    beq .L_0200992c
    b .L_02009930
.L_0200992c:
    str r3, [r1], #0x4
.L_02009930:
    beq .L_02009938
    b .L_0200993c
.L_02009938:
    sub r12, r12, #0x4
.L_0200993c:
    beq .L_02009944
    b .L_02009948
.L_02009944:
    mov lr, #0x0
.L_02009948:
    cmp r12, #0x0
    bgt .L_02009954
    b .L_02009958
.L_02009954:
    mov r5, r5, lsl #1
.L_02009958:
    bgt .L_020098c8
    b .L_020098b8
.L_02009960:
    add sp, sp, #0x4
    ldmfd sp!, {r4-r11, lr}
    bx lr
    .size MI_UncompressHuffman, .-MI_UncompressHuffman
