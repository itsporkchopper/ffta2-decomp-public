; Interrupt_ResumeWithThreadScheduling: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsThreadInfo
    .extern gOsIrqWaitQueue
    .extern CP_SaveContext
    .extern CPi_RestoreContext
    .global Interrupt_ResumeWithThreadScheduling
    .type Interrupt_ResumeWithThreadScheduling, @function
    .arm
Interrupt_ResumeWithThreadScheduling:
    ldr r12, .L_01ff81d4
    mov r3, #0x0
    ldr r12, [r12]
    mov r2, #0x1
    cmp r12, #0x0
    beq .L_01ff80b8
.L_01ff8080:
    str r2, [r12, #0x64]
    str r3, [r12, #0x78]
    str r3, [r12, #0x7c]
    ldr r0, [r12, #0x80]
    str r3, [r12, #0x80]
    mov r12, r0
    cmp r12, #0x0
    bne .L_01ff8080
    ldr r12, .L_01ff81d4
    str r3, [r12]
    str r3, [r12, #0x4]
    ldr r12, .L_01ff81d8
    mov r1, #0x1
    strh r1, [r12]
.L_01ff80b8:
    ldr r12, .L_01ff81d8
    ldrh r1, [r12]
    cmp r1, #0x0
    beq .L_01ff80cc
    b .L_01ff80d0
.L_01ff80cc:
    ldr pc, [sp], #0x4
.L_01ff80d0:
    mov r1, #0x0
    strh r1, [r12]
    mov r3, #0xd2
    msr cpsr_c, r3
    add r2, r12, #0x8
    ldr r1, [r2]
.L_01ff80e8:
    cmp r1, #0x0
    bne .L_01ff80f4
    b .L_01ff80f8
.L_01ff80f4:
    ldrh r0, [r1, #0x64]
.L_01ff80f8:
    bne .L_01ff8100
    b .L_01ff8104
.L_01ff8100:
    cmp r0, #0x1
.L_01ff8104:
    bne .L_01ff810c
    b .L_01ff8110
.L_01ff810c:
    ldr r1, [r1, #0x68]
.L_01ff8110:
    bne .L_01ff80e8
    cmp r1, #0x0
    bne .L_01ff8128
.L_01ff811c:
    mov r3, #0x92
    msr cpsr_c, r3
    ldr pc, [sp], #0x4
.L_01ff8128:
    ldr r0, [r12, #0x4]
    cmp r1, r0
    beq .L_01ff811c
    ldr r3, [r12, #0xc]
    cmp r3, #0x0
    beq .L_01ff8150
    stmfd sp!, {r0, r1, r12}
    mov lr, pc
    bx r3
    ldmfd sp!, {r0, r1, r12}
.L_01ff8150:
    str r1, [r12, #0x4]
    mrs r2, spsr
    str r2, [r0]!
    stmfd sp!, {r0, r1}
    add r0, r0, #0x0
    add r0, r0, #0x48
    ldr r1, .L_01ff81dc
    blx r1
    ldmfd sp!, {r0, r1}
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    ldmib sp!, {r2, r3, r12, lr}
    stmib r0!, {r2-r12, sp, lr}^
    stmib r0!, {lr}
    mov r3, #0xd3
    msr cpsr_c, r3
    stmib r0!, {sp}
    stmfd sp!, {r1}
    add r0, r1, #0x0
    add r0, r0, #0x48
    ldr r1, .L_01ff81e0
    blx r1
    ldmfd sp!, {r1}
    ldr sp, [r1, #0x44]
    mov r3, #0xd2
    msr cpsr_c, r3
    ldr r2, [r1]!
    msr spsr_fc, r2
    ldr lr, [r1, #0x40]
    ldmib r1, {r0-r12, sp, lr}^
    mov r0, r0
    stmda sp!, {r0-r3, r12, lr}
    ldmfd sp!, {pc}
.L_01ff81d4:
    .word gOsIrqWaitQueue
.L_01ff81d8:
    .word gOsThreadInfo
.L_01ff81dc:
    .word CP_SaveContext
.L_01ff81e0:
    .word CPi_RestoreContext
    .size Interrupt_ResumeWithThreadScheduling, .-Interrupt_ResumeWithThreadScheduling
