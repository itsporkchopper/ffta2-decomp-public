; MATH_QSort: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MATH_QSort
    .type MATH_QSort, @function
    .arm
MATH_QSort:
    stmfd sp!, {r4-r11, lr}
    cmp r1, #0x1
    ble .L_020113b8
    ldr r4, [sp, #0x24]
    mov r11, r3
    mov r8, r2
    cmp r4, #0x0
    bne .L_02011108
    clz r2, r1
    rsb r2, r2, #0x20
    mov r2, r2, lsl #3
    sub sp, sp, r2
    mov r4, sp
    str r2, [sp, #-0x4]!
.L_02011108:
    sub r1, r1, #0x1
    mla r1, r1, r8, r0
    mov r5, r4
    str r0, [r4], #0x4
    str r1, [r4], #0x4
    clz r2, r8
    rsb r2, r2, #0x20
    str r2, [sp, #-0x4]!
.L_02011128:
    cmp r4, r5
    beq .L_02011388
    ldr r7, [r4, #-0x4]
    ldr r6, [r4, #-0x8]!
    sub r2, r7, r6
    cmp r2, r8
    bne .L_0201119c
    mov r0, r6
    mov r1, r7
    blx r11
    cmp r0, #0x0
    ble .L_02011128
    mov r0, r8
    tst r0, #0x3
    beq .L_02011180
.L_02011164:
    ldrb r1, [r6]
    subs r0, r0, #0x1
    swpb r1, r1, [r7]
    add r7, r7, #0x1
    strb r1, [r6], #0x1
    bne .L_02011164
    b .L_02011128
.L_02011180:
    ldr r1, [r6]
    subs r0, r0, #0x4
    swp r1, r1, [r7]
    add r7, r7, #0x4
    str r1, [r6], #0x4
    bne .L_02011180
    b .L_02011128
.L_0201119c:
    ldr r3, [sp]
    sub r2, r7, r6
    mov r2, r2, lsr r3
    mla r2, r2, r8, r6
    mov r3, r6
    mov r0, r8
    mov r2, r2
    tst r0, #0x3
    beq .L_020111dc
.L_020111c0:
    ldrb r1, [r2]
    subs r0, r0, #0x1
    swpb r1, r1, [r3]
    add r3, r3, #0x1
    strb r1, [r2], #0x1
    bne .L_020111c0
    b .L_020111f4
.L_020111dc:
    ldr r1, [r2]
    subs r0, r0, #0x4
    swp r1, r1, [r3]
    add r3, r3, #0x4
    str r1, [r2], #0x4
    bne .L_020111dc
.L_020111f4:
    mov r9, r6
    mov r10, r7
    add r9, r9, r8
.L_02011200:
    cmp r9, r7
    bge .L_02011228
    mov r1, r6
    mov r0, r9
    blx r11
    cmp r0, #0x0
    blt .L_02011220
    b .L_02011224
.L_02011220:
    add r9, r9, r8
.L_02011224:
    blt .L_02011200
.L_02011228:
    mov r1, r6
    mov r0, r10
    blx r11
    cmp r0, #0x0
    bgt .L_02011240
    b .L_02011244
.L_02011240:
    sub r10, r10, r8
.L_02011244:
    bgt .L_02011228
    cmp r9, r10
    bge .L_020112a8
    mov r2, r9
    mov r3, r10
    mov r0, r8
    tst r0, #0x3
    beq .L_02011280
.L_02011264:
    ldrb r1, [r2]
    subs r0, r0, #0x1
    swpb r1, r1, [r3]
    add r3, r3, #0x1
    strb r1, [r2], #0x1
    bne .L_02011264
    b .L_02011298
.L_02011280:
    ldr r1, [r2]
    subs r0, r0, #0x4
    swp r1, r1, [r3]
    add r3, r3, #0x4
    str r1, [r2], #0x4
    bne .L_02011280
.L_02011298:
    add r9, r9, r8
    sub r10, r10, r8
    cmp r9, r10
    ble .L_02011200
.L_020112a8:
    mov r2, r6
    mov r3, r10
    mov r0, r8
    tst r0, #0x3
    beq .L_020112d8
.L_020112bc:
    ldrb r1, [r2]
    subs r0, r0, #0x1
    swpb r1, r1, [r3]
    add r3, r3, #0x1
    strb r1, [r2], #0x1
    bne .L_020112bc
    b .L_020112f0
.L_020112d8:
    ldr r1, [r2]
    subs r0, r0, #0x4
    swp r1, r1, [r3]
    add r3, r3, #0x4
    str r1, [r2], #0x4
    bne .L_020112d8
.L_020112f0:
    sub r2, r10, r6
    sub r3, r7, r10
    cmp r2, r3
    ble .L_02011344
    sub r2, r10, r8
    cmp r6, r2
    blt .L_02011310
    b .L_02011314
.L_02011310:
    str r6, [r4], #0x4
.L_02011314:
    blt .L_0201131c
    b .L_02011320
.L_0201131c:
    str r2, [r4], #0x4
.L_02011320:
    add r2, r10, r8
    cmp r2, r7
    blt .L_02011330
    b .L_02011334
.L_02011330:
    str r2, [r4], #0x4
.L_02011334:
    blt .L_0201133c
    b .L_02011340
.L_0201133c:
    str r7, [r4], #0x4
.L_02011340:
    b .L_02011128
.L_02011344:
    add r2, r10, r8
    cmp r2, r7
    blt .L_02011354
    b .L_02011358
.L_02011354:
    str r2, [r4], #0x4
.L_02011358:
    blt .L_02011360
    b .L_02011364
.L_02011360:
    str r7, [r4], #0x4
.L_02011364:
    sub r2, r10, r8
    cmp r6, r2
    blt .L_02011374
    b .L_02011378
.L_02011374:
    str r6, [r4], #0x4
.L_02011378:
    blt .L_02011380
    b .L_02011384
.L_02011380:
    str r2, [r4], #0x4
.L_02011384:
    b .L_02011128
.L_02011388:
    add sp, sp, #0x4
    sub r4, r4, #0x4
    cmp r4, sp
    beq .L_0201139c
    b .L_020113a0
.L_0201139c:
    ldr r0, [sp]
.L_020113a0:
    beq .L_020113a8
    b .L_020113ac
.L_020113a8:
    add r0, r0, #0x4
.L_020113ac:
    beq .L_020113b4
    b .L_020113b8
.L_020113b4:
    add sp, sp, r0
.L_020113b8:
    ldmfd sp!, {r4-r11, lr}
    bx lr
    .size MATH_QSort, .-MATH_QSort
