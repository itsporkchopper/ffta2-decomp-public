; MI_CpuFill8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_CpuFill8
    .type MI_CpuFill8, @function
    .arm
MI_CpuFill8:
    cmp r2, #0x0
    beq .L_020095a0
    b .L_020095a4
.L_020095a0:
    bx lr
.L_020095a4:
    tst r0, #0x1
    beq .L_020095d0
    ldrh r12, [r0, #-0x1]
    and r12, r12, #0xff
    orr r3, r12, r1, lsl #8
    strh r3, [r0, #-0x1]
    add r0, r0, #0x1
    subs r2, r2, #0x1
    beq .L_020095cc
    b .L_020095d0
.L_020095cc:
    bx lr
.L_020095d0:
    cmp r2, #0x2
    bcc .L_02009628
    orr r1, r1, r1, lsl #8
    tst r0, #0x2
    beq .L_020095f8
    strh r1, [r0], #0x2
    subs r2, r2, #0x2
    beq .L_020095f4
    b .L_020095f8
.L_020095f4:
    bx lr
.L_020095f8:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #0x3
    beq .L_02009618
    sub r2, r2, r3
    add r12, r3, r0
.L_0200960c:
    str r1, [r0], #0x4
    cmp r0, r12
    bcc .L_0200960c
.L_02009618:
    tst r2, #0x2
    bne .L_02009624
    b .L_02009628
.L_02009624:
    strh r1, [r0], #0x2
.L_02009628:
    tst r2, #0x1
    beq .L_02009634
    b .L_02009638
.L_02009634:
    bx lr
.L_02009638:
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
    .size MI_CpuFill8, .-MI_CpuFill8
