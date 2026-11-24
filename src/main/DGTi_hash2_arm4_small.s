; DGTi_hash2_arm4_small: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global DGTi_hash2_arm4_small
    .type DGTi_hash2_arm4_small, @function
    .arm
DGTi_hash2_arm4_small:
    stmfd sp!, {r4-r12, lr}
    ldmia r0, {r3, r9-r12}
    sub sp, sp, #0x84
    str r2, [sp, #0x80]
.L_0200d45c:
    ldr r8, [pc, #-0x28]
    ldr r7, [pc, #-0x30]
    mov r6, sp
    mov r5, #0x0
.L_0200d46c:
    ldr r4, [r1], #0x4
    add r2, r8, r12
    add r2, r2, r3, ror #27
    and lr, r4, r7
    and r4, r7, r4, ror #24
    orr r4, r4, lr, ror #8
    str r4, [r6, #0x40]
    str r4, [r6], #0x4
    add r2, r2, r4
    eor r4, r10, r11
    and r4, r4, r9
    eor r4, r4, r11
    add r2, r2, r4
    mov r9, r9, ror #2
    mov r12, r11
    mov r11, r10
    mov r10, r9
    mov r9, r3
    mov r3, r2
    add r5, r5, #0x4
    cmp r5, #0x40
    blt .L_0200d46c
    mov r7, #0x0
    mov r6, sp
.L_0200d4cc:
    ldr r2, [r6]
    ldr r5, [r6, #0x8]
    ldr r4, [r6, #0x20]
    ldr lr, [r6, #0x34]
    eor r2, r2, r5
    eor r4, r4, lr
    eor r2, r2, r4
    mov r2, r2, ror #31
    str r2, [r6, #0x40]
    str r2, [r6], #0x4
    add r2, r2, r12
    add r2, r2, r8
    add r2, r2, r3, ror #27
    eor r4, r10, r11
    and r4, r4, r9
    eor r4, r4, r11
    add r2, r2, r4
    mov r9, r9, ror #2
    mov r12, r11
    mov r11, r10
    mov r10, r9
    mov r9, r3
    mov r3, r2
    add r7, r7, #0x4
    cmp r7, #0x10
    blt .L_0200d4cc
    ldr r8, [pc, #-0xfc]
    mov r7, #0x0
.L_0200d53c:
    ldr r2, [r6]
    ldr r4, [r6, #0x8]
    ldr lr, [r6, #0x20]
    ldr r5, [r6, #0x34]
    eor r2, r2, r4
    eor lr, lr, r5
    eor r2, r2, lr
    mov r2, r2, ror #31
    str r2, [r6, #0x40]
    str r2, [r6], #0x4
    add r2, r2, r12
    add r2, r2, r8
    add r2, r2, r3, ror #27
    eor lr, r9, r10
    eor lr, lr, r11
    add r2, r2, lr
    mov r9, r9, ror #2
    mov r12, r11
    mov r11, r10
    mov r10, r9
    mov r9, r3
    mov r3, r2
    add r7, r7, #0x1
    cmp r7, #0xc
    moveq r6, sp
    cmp r7, #0x14
    blt .L_0200d53c
    ldr r8, [pc, #-0x16c]
    mov r7, #0x0
.L_0200d5b0:
    ldr r2, [r6]
    ldr lr, [r6, #0x8]
    ldr r5, [r6, #0x20]
    ldr r4, [r6, #0x34]
    eor r2, r2, lr
    eor r5, r5, r4
    eor r2, r2, r5
    mov r2, r2, ror #31
    str r2, [r6, #0x40]
    str r2, [r6], #0x4
    add r2, r2, r12
    add r2, r2, r8
    add r2, r2, r3, ror #27
    orr r5, r9, r10
    and r5, r5, r11
    and r4, r9, r10
    orr r5, r5, r4
    add r2, r2, r5
    mov r9, r9, ror #2
    mov r12, r11
    mov r11, r10
    mov r10, r9
    mov r9, r3
    mov r3, r2
    add r7, r7, #0x1
    cmp r7, #0x8
    moveq r6, sp
    cmp r7, #0x14
    blt .L_0200d5b0
    ldr r8, [pc, #-0x1e4]
    mov r7, #0x0
.L_0200d62c:
    ldr r2, [r6]
    ldr r5, [r6, #0x8]
    ldr r4, [r6, #0x20]
    ldr lr, [r6, #0x34]
    eor r2, r2, r5
    eor r4, r4, lr
    eor r2, r2, r4
    mov r2, r2, ror #31
    str r2, [r6, #0x40]
    str r2, [r6], #0x4
    add r2, r2, r12
    add r2, r2, r8
    add r2, r2, r3, ror #27
    eor r4, r9, r10
    eor r4, r4, r11
    add r2, r2, r4
    mov r9, r9, ror #2
    mov r12, r11
    mov r11, r10
    mov r10, r9
    mov r9, r3
    mov r3, r2
    add r7, r7, #0x1
    cmp r7, #0x4
    moveq r6, sp
    cmp r7, #0x14
    blt .L_0200d62c
    ldmia r0, {r2, r4, r6, r7, lr}
    add r3, r3, r2
    add r9, r9, r4
    add r10, r10, r6
    add r11, r11, r7
    add r12, r12, lr
    stmia r0, {r3, r9-r12}
    ldr lr, [sp, #0x80]
    subs lr, lr, #0x40
    str lr, [sp, #0x80]
    bgt .L_0200d45c
    add sp, sp, #0x84
    ldmfd sp!, {r4-r12, pc}
    .size DGTi_hash2_arm4_small, .-DGTi_hash2_arm4_small
