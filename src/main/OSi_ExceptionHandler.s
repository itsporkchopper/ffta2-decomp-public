; OSi_ExceptionHandler: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsExceptionState
    .extern OSi_GetAndDisplayContext
    .global OSi_ExceptionHandler
    .type OSi_ExceptionHandler, @function
    .arm
OSi_ExceptionHandler:
    ldr r12, .L_02008400
    ldr r12, [r12]
    cmp r12, #0x0
    bne .L_02008398
    b .L_0200839c
.L_02008398:
    mov lr, pc
.L_0200839c:
    bne .L_020083a4
    b .L_020083a8
.L_020083a4:
    bx r12
.L_020083a8:
    ldr r12, .L_02008404
    stmdb r12!, {r0-r3, sp, lr}
    and r0, sp, #0x1
    mov sp, r12
    mrs r1, cpsr
    and r1, r1, #0x1f
    teq r1, #0x17
    bne .L_020083d0
    bl OSi_GetAndDisplayContext
    b .L_020083dc
.L_020083d0:
    teq r1, #0x1b
    bne .L_020083dc
    bl OSi_GetAndDisplayContext
.L_020083dc:
    ldr r12, .L_02008400
    ldr r12, [r12]
    cmp r12, #0x0
.L_020083e8:
    beq .L_020083e8
.L_020083ec:
    mov r0, r0
    b .L_020083ec
    ldmfd sp!, {r0-r3, r12, lr}
    mov sp, r12
    bx lr
.L_02008400:
    .word gOsExceptionState
.L_02008404:
    .word 0x02000000
    .size OSi_ExceptionHandler, .-OSi_ExceptionHandler
