; func_020197cc: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern data_02121990
    .global func_020197cc
    .type func_020197cc, @function
    .arm
func_020197cc:
    stmfd sp!, {lr}
    mov r2, #0xff
    cmp r0, r2, lsl #23
    bcs .L_02019870
    movs r12, r0, lsr #23
    beq .L_02019850
    bic r0, r0, r2, lsl #23
    orr r0, r0, #0x800000
.L_020197ec:
    movs r12, r12, asr #1
    bcs .L_020197fc
    sub r12, r12, #0x1
    mov r0, r0, lsl #1
.L_020197fc:
    movs r1, r0, lsl #1
    mov r0, #0x0
    mov r2, #0x0
    mov lr, #0x1000000
.L_0201980c:
    add r3, r2, lr
    cmp r3, r1
    addle r2, r3, lr
    suble r1, r1, r3
    addle r0, r0, lr
    mov r1, r1, lsl #1
    movs lr, lr, lsr #1
    bne .L_0201980c
    cmp r1, #0x0
    biceq r0, r0, #0x1
    movs r0, r0, lsr #1
    adc r0, r0, #0x0
    add r0, r0, #0x20000000
    sub r0, r0, #0x800000
    add r0, r0, r12, lsl #23
    ldmfd sp!, {lr}
    bx lr
.L_02019850:
    cmp r0, #0x0
    ldmeqfd sp!, {lr}
    bxeq lr
    clz r12, r0
    movs r0, r0, lsl r12
    rsb r12, r12, #0x9
    mov r0, r0, lsr #8
    b .L_020197ec
.L_02019870:
    ldmeqfd sp!, {lr}
    bxeq lr
    tst r0, #0x80000000
    beq .L_0201988c
    bics r3, r0, #0x80000000
    ldmeqfd sp!, {lr}
    bxeq lr
.L_0201988c:
    ldr r2, .L_020198a8
    orr r0, r0, r2
    ldr r3, .L_020198ac
    mov r4, #0x21
    str r4, [r3]
    ldmfd sp!, {lr}
    bx lr
.L_020198a8:
    .word 0x7fc00000
.L_020198ac:
    .word data_02121990
    .size func_020197cc, .-func_020197cc
