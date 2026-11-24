; MI_UncompressLZ8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_UncompressLZ8
    .type MI_UncompressLZ8, @function
    .arm
MI_UncompressLZ8:
    stmfd sp!, {r4-r6, lr}
    ldr r5, [r0], #0x4
    mov r2, r5, lsr #8
.L_020097e4:
    cmp r2, #0x0
    ble .L_0200986c
    ldrb lr, [r0], #0x1
    mov r4, #0x8
.L_020097f4:
    subs r4, r4, #0x1
    blt .L_020097e4
    tst lr, #0x80
    bne .L_02009818
    ldrb r6, [r0], #0x1
    swpb r6, r6, [r1]
    add r1, r1, #0x1
    sub r2, r2, #0x1
    b .L_02009854
.L_02009818:
    ldrb r5, [r0]
    mov r6, #0x3
    add r3, r6, r5, asr #4
    ldrb r6, [r0], #0x1
    and r5, r6, #0xf
    mov r12, r5, lsl #8
    ldrb r6, [r0], #0x1
    orr r5, r6, r12
    add r12, r5, #0x1
    sub r2, r2, r3
.L_02009840:
    ldrb r5, [r1, -r12]
    swpb r5, r5, [r1]
    add r1, r1, #0x1
    subs r3, r3, #0x1
    bgt .L_02009840
.L_02009854:
    cmp r2, #0x0
    bgt .L_02009860
    b .L_02009864
.L_02009860:
    mov lr, lr, lsl #1
.L_02009864:
    bgt .L_020097f4
    b .L_020097e4
.L_0200986c:
    ldmfd sp!, {r4-r6, lr}
    bx lr
    .size MI_UncompressLZ8, .-MI_UncompressLZ8
