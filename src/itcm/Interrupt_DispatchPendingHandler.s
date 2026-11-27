; Interrupt_DispatchPendingHandler: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsIrqHandlerTable
    .extern Interrupt_ResumeWithThreadScheduling
    .global Interrupt_DispatchPendingHandler
    .type Interrupt_DispatchPendingHandler, @function
    .arm
Interrupt_DispatchPendingHandler:
    stmfd sp!, {lr}
    mov r12, #0x4000000
    add r12, r12, #0x210
    ldr r1, [r12, #-0x8]
    cmp r1, #0x0
    beq .L_01ff801c
    b .L_01ff8020
.L_01ff801c:
    ldmfd sp!, {pc}
.L_01ff8020:
    ldmia r12, {r1, r2}
    ands r1, r1, r2
    beq .L_01ff8030
    b .L_01ff8034
.L_01ff8030:
    ldmfd sp!, {pc}
.L_01ff8034:
    mov r3, #0x80000000
.L_01ff8038:
    clz r0, r1
    bics r1, r1, r3, lsr r0
    bne .L_01ff8038
    mov r1, r3, lsr r0
    str r1, [r12, #0x4]
    rsbs r0, r0, #0x1f
    ldr r1, .L_01ff8060
    ldr r0, [r1, r0, lsl #2]
    ldr lr, .L_01ff8064
    bx r0
.L_01ff8060:
    .word gOsIrqHandlerTable
.L_01ff8064:
    .word Interrupt_ResumeWithThreadScheduling
    .size Interrupt_DispatchPendingHandler, .-Interrupt_DispatchPendingHandler
