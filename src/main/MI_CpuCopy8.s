; MI_CpuCopy8: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_CpuCopy8
    .type MI_CpuCopy8, @function
    .arm
MI_CpuCopy8:
    cmp r2, #0x0
    beq .L_0200965c
    b .L_02009660
.L_0200965c:
    bx lr
.L_02009660:
    tst r1, #0x1
    beq .L_020096b8
    ldrh r12, [r1, #-0x1]
    and r12, r12, #0xff
    tst r0, #0x1
    bne .L_0200967c
    b .L_02009680
.L_0200967c:
    ldrh r3, [r0, #-0x1]
.L_02009680:
    bne .L_02009688
    b .L_0200968c
.L_02009688:
    mov r3, r3, lsr #8
.L_0200968c:
    beq .L_02009694
    b .L_02009698
.L_02009694:
    ldrh r3, [r0]
.L_02009698:
    orr r3, r12, r3, lsl #8
    strh r3, [r1, #-0x1]
    add r0, r0, #0x1
    add r1, r1, #0x1
    subs r2, r2, #0x1
    beq .L_020096b4
    b .L_020096b8
.L_020096b4:
    bx lr
.L_020096b8:
    eor r12, r1, r0
    tst r12, #0x1
    beq .L_02009714
    bic r0, r0, #0x1
    ldrh r12, [r0], #0x2
    mov r3, r12, lsr #8
    subs r2, r2, #0x2
    bcc .L_020096f0
.L_020096d8:
    ldrh r12, [r0], #0x2
    orr r12, r3, r12, lsl #8
    strh r12, [r1], #0x2
    mov r3, r12, lsr #16
    subs r2, r2, #0x2
    bcs .L_020096d8
.L_020096f0:
    tst r2, #0x1
    beq .L_020096fc
    b .L_02009700
.L_020096fc:
    bx lr
.L_02009700:
    ldrh r12, [r1]
    and r12, r12, #0xff00
    orr r12, r12, r3
    strh r12, [r1]
    bx lr
.L_02009714:
    tst r12, #0x2
    beq .L_02009740
    bics r3, r2, #0x1
    beq .L_020097a4
    sub r2, r2, r3
    add r12, r3, r1
.L_0200972c:
    ldrh r3, [r0], #0x2
    strh r3, [r1], #0x2
    cmp r1, r12
    bcc .L_0200972c
    b .L_020097a4
.L_02009740:
    cmp r2, #0x2
    bcc .L_020097a4
    tst r1, #0x2
    beq .L_02009768
    ldrh r3, [r0], #0x2
    strh r3, [r1], #0x2
    subs r2, r2, #0x2
    beq .L_02009764
    b .L_02009768
.L_02009764:
    bx lr
.L_02009768:
    bics r3, r2, #0x3
    beq .L_02009788
    sub r2, r2, r3
    add r12, r3, r1
.L_02009778:
    ldr r3, [r0], #0x4
    str r3, [r1], #0x4
    cmp r1, r12
    bcc .L_02009778
.L_02009788:
    tst r2, #0x2
    bne .L_02009794
    b .L_02009798
.L_02009794:
    ldrh r3, [r0], #0x2
.L_02009798:
    bne .L_020097a0
    b .L_020097a4
.L_020097a0:
    strh r3, [r1], #0x2
.L_020097a4:
    tst r2, #0x1
    beq .L_020097b0
    b .L_020097b4
.L_020097b0:
    bx lr
.L_020097b4:
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
    .size MI_CpuCopy8, .-MI_CpuCopy8
