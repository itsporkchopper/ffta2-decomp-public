; Crt_InitArm9Memory: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gOsIrqHandlerTable
    .extern gCrtArm9DtcmMpuRegionConfigValueAlias
    .global Crt_InitArm9Memory
    .type Crt_InitArm9Memory, @function
    .arm
Crt_InitArm9Memory:
    mrc p15, 0, r0, c1, c0, 0
    ldr r1, .L_02000b68
    bic r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0
    mov r0, #0x0
    mcr p15, 0, r0, c7, c5, 0
    mcr p15, 0, r0, c7, c6, 0
    mcr p15, 0, r0, c7, c10, 4
    ldr r0, .L_02000b6c
    mcr p15, 0, r0, c6, c0, 0
    ldr r0, .L_02000b70
    mcr p15, 0, r0, c6, c1, 0
    ldr r0, .L_02000b74
    mcr p15, 0, r0, c6, c2, 0
    ldr r0, .L_02000b78
    mcr p15, 0, r0, c6, c3, 0
    ldr r0, .L_02000b7c
    orr r0, r0, #0x1a
    orr r0, r0, #0x1
    mcr p15, 0, r0, c6, c4, 0
    ldr r0, .L_02000b80
    mcr p15, 0, r0, c6, c5, 0
    ldr r0, .L_02000b84
    mcr p15, 0, r0, c6, c6, 0
    ldr r0, .L_02000b88
    mcr p15, 0, r0, c6, c7, 0
    mov r0, #0x20
    mcr p15, 0, r0, c9, c1, 1
    ldr r0, .L_02000b7c
    orr r0, r0, #0xa
    mcr p15, 0, r0, c9, c1, 0
    mov r0, #0x42
    mcr p15, 0, r0, c2, c0, 1
    mov r0, #0x42
    mcr p15, 0, r0, c2, c0, 0
    mov r0, #0x2
    mcr p15, 0, r0, c3, c0, 0
    ldr r0, .L_02000b8c
    mcr p15, 0, r0, c5, c0, 3
    ldr r0, .L_02000b90
    mcr p15, 0, r0, c5, c0, 2
    mrc p15, 0, r0, c1, c0, 0
    ldr r1, .L_02000b94
    orr r0, r0, r1
    mcr p15, 0, r0, c1, c0, 0
    bx lr
.L_02000b68:
    .word 0x000f9005
.L_02000b6c:
    .word 0x04000033
.L_02000b70:
    .word 0x0200002d
.L_02000b74:
    .word gCrtArm9DtcmMpuRegionConfigValueAlias
.L_02000b78:
    .word 0x08000035
.L_02000b7c:
    .word gOsIrqHandlerTable
.L_02000b80:
    .word 0x0100002f
.L_02000b84:
    .word 0xffff001d
.L_02000b88:
    .word 0x027ff017
.L_02000b8c:
    .word 0x05100011
.L_02000b90:
    .word 0x15111011
.L_02000b94:
    .word 0x0005707d
    .size Crt_InitArm9Memory, .-Crt_InitArm9Memory
