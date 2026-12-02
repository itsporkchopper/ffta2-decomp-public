; Task_InitializeResumeContext: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Task_InitializeResumeContext
    .type Task_InitializeResumeContext, @function
    .global Task_ReturnToSchedulerForRestart
    .global Task_SwitchResumeContext
    .global Task_ResumeTrampoline
    .global Task_ResumeTrampolineReturn
    .global Task_SaveContextAndYieldToScheduler
    .global Thread_CallOnStackWithArgumentArray
    .arm
Task_InitializeResumeContext:
    ldr r12, .L_0201deec
    str r7, [r0, #0xc]
    str r8, [r0, #0x10]
    str r9, [r0, #0x14]
    str r10, [r0, #0x18]
    str r11, [r0, #0x1c]
    str r12, [r0, #0x24]
    mov pc, lr
Task_ResumeTrampoline:
    ldr lr, [pc, #0x88]
    mov r0, r5
    mov pc, r4
Task_ResumeTrampolineReturn:
    ldr r12, [pc, #0x80]
    mov r0, #0x0
    b .L_0201dea8
Task_ReturnToSchedulerForRestart:
    ldr r12, [pc, #0x74]
    mov r0, #0x1
    b .L_0201dea8
Task_SwitchResumeContext:
    ldr r12, [pc, #0x68]
    str r0, [r12]
    str r1, [r12, #0x4]
    stmia r0!, {r4-r11, sp, lr}
    ldmia r1!, {r4-r11, sp, lr}
    mov pc, lr
Task_SaveContextAndYieldToScheduler:
    ldr r12, [pc, #0x50]
    ldr r1, [r12, #0x4]
    stmia r1!, {r4-r11, sp, lr}
.L_0201dea8:
    ldr r1, [r12]
    ldmia r1!, {r4-r11, sp, lr}
    mov pc, lr
Thread_CallOnStackWithArgumentArray:
    mov r12, r0
    str lr, [r1, #-0x4]
    str sp, [r1, #-0x8]
    sub r1, r1, #0x8
    mov sp, r1
    ldr r0, [r2]
    ldr r1, [r2, #0x4]
    ldr r3, [r2, #0xc]
    ldr r2, [r2, #0x8]
    blx r12
    add r12, sp, #0x8
    ldr lr, [r12, #-0x4]
    ldr sp, [r12, #-0x8]
    mov pc, lr
.L_0201deec:
    .word Task_ResumeTrampoline
    .size Task_InitializeResumeContext, .-Task_InitializeResumeContext
