; Entry: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern INITi_CpuClear32
    .extern gOsIrqHandlerTable
    .extern Interrupt_DispatchPendingHandler
    .extern MIi_UncompressBackward
    .extern Crt_LoadAutoloadSections
    .extern Crt_InitArm9Memory
    .extern NitroStartUp
    .extern _fp_init
    .extern __call_static_initializers
    .extern main
    .global Entry
    .type Entry, @function
    .arm
Entry:
    mov r12, #0x4000000
    str r12, [r12, #0x208]
.L_02000808:
    ldrh r0, [r12, #0x6]
    cmp r0, #0x0
    bne .L_02000808
    bl Crt_InitArm9Memory
    mov r0, #0x13
    msr cpsr_c, r0
    ldr r0, .L_02000930
    add r0, r0, #0x3fc0
    mov sp, r0
    mov r0, #0x12
    msr cpsr_c, r0
    ldr r0, .L_02000930
    add r0, r0, #0x3fc0
    sub r0, r0, #0x40
    sub sp, r0, #0x4
    tst sp, #0x4
    beq .L_02000850
    b .L_02000854
.L_02000850:
    sub sp, sp, #0x4
.L_02000854:
    ldr r1, .L_02000934
    sub r1, r0, r1
    mov r0, #0x1f
    msr cpsr_fsxc, r0
    sub sp, r1, #0x4
    mov r0, #0x0
    ldr r1, .L_02000930
    mov r2, #0x4000
    bl INITi_CpuClear32
    mov r0, #0x0
    ldr r1, .L_02000938
    mov r2, #0x400
    bl INITi_CpuClear32
    mov r0, #0x200
    ldr r1, .L_0200093c
    mov r2, #0x400
    bl INITi_CpuClear32
    ldr r1, .L_02000940
    ldr r0, [r1, #0x14]
    bl MIi_UncompressBackward
    bl Crt_LoadAutoloadSections
    ldr r0, .L_02000940
    ldr r1, [r0, #0xc]
    ldr r2, [r0, #0x10]
    mov r3, r1
    mov r0, #0x0
.L_020008bc:
    cmp r1, r2
    bcc .L_020008c8
    b .L_020008cc
.L_020008c8:
    str r0, [r1], #0x4
.L_020008cc:
    bcc .L_020008bc
    bic r1, r3, #0x1f
.L_020008d4:
    mcr p15, 0, r0, c7, c10, 4
    mcr p15, 0, r1, c7, c5, 1
    mcr p15, 0, r1, c7, c14, 1
    add r1, r1, #0x20
    cmp r1, r2
    blt .L_020008d4
    ldr r1, .L_02000944
    str r0, [r1]
    ldr r1, .L_02000930
    add r1, r1, #0x3fc0
    add r1, r1, #0x3c
    ldr r0, .L_02000948
    str r0, [r1]
    bl _fp_init
    bl NitroStartUp
    bl __call_static_initializers
    ldr r1, .L_0200094c
    ldr lr, .L_02000950
    tst sp, #0x4
    bne .L_02000928
    b .L_0200092c
.L_02000928:
    sub sp, sp, #0x4
.L_0200092c:
    bx r1
.L_02000930:
    .word gOsIrqHandlerTable
.L_02000934:
    .word 0x00000400
.L_02000938:
    .word 0x05000000
.L_0200093c:
    .word 0x07000000
.L_02000940:
    .word 0x02000ba0
.L_02000944:
    .word 0x027fff9c
.L_02000948:
    .word Interrupt_DispatchPendingHandler
.L_0200094c:
    .word main
.L_02000950:
    .word 0xffff0000
    .size Entry, .-Entry
