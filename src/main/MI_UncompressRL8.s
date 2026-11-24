; MI_UncompressRL8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_UncompressRL8
    .type MI_UncompressRL8, @function
    .arm
MI_UncompressRL8:
    stmfd sp!, {r4, r5, r7}
    ldmia r0!, {r3}
    mov r7, r3, lsr #8
.L_02009978:
    cmp r7, #0x0
    ble .L_020099d0
    ldrb r4, [r0], #0x1
    ands r2, r4, #0x7f
    tst r4, #0x80
    bne .L_020099b0
    add r2, r2, #0x1
    sub r7, r7, r2
.L_02009998:
    ldrb r3, [r0], #0x1
    swpb r3, r3, [r1]
    add r1, r1, #0x1
    subs r2, r2, #0x1
    bgt .L_02009998
    b .L_02009978
.L_020099b0:
    add r2, r2, #0x3
    sub r7, r7, r2
    ldrb r5, [r0], #0x1
.L_020099bc:
    swpb r4, r5, [r1]
    add r1, r1, #0x1
    subs r2, r2, #0x1
    bgt .L_020099bc
    b .L_02009978
.L_020099d0:
    ldmfd sp!, {r4, r5, r7}
    bx lr
    .size MI_UncompressRL8, .-MI_UncompressRL8
