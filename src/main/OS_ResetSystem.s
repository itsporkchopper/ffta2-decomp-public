; OS_ResetSystem: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern MI_StopDma
    .extern OS_ResetRequestIrqMask
    .extern OS_SetIrqMask
    .extern OS_Terminate
    .extern OSi_DoResetSystem
    .extern OS_GetLockID
    .extern OSi_SendToPxi
    .extern CARD_LockRom
    .global OS_ResetSystem
    .type OS_ResetSystem, @function
    .arm
OS_ResetSystem:
    stmfd sp!, {r4, lr}
    ldr r1, .L_02008d08
    mov r4, r0
    ldrh r0, [r1]
    cmp r0, #0x2
    moveq r0, #0x1
    movne r0, #0x0
    cmp r0, #0x0
    beq .L_02008ca0
    bl OS_Terminate
.L_02008ca0:
    bl OS_GetLockID
    mov r0, r0, lsl #16
    mov r0, r0, lsr #16
    bl CARD_LockRom
    ldr r0, .L_02008d0c
    bl MI_StopDma
    ldr r0, .L_02008d10
    bl MI_StopDma
    ldr r0, .L_02008d14
    bl MI_StopDma
    ldr r0, .L_02008d18
    bl MI_StopDma
    ldr r0, .L_02008d1c
    bl OS_SetIrqMask
    ldr r0, .L_02008d20
    bl OS_ResetRequestIrqMask
    ldr r1, .L_02008d24
    ldr r0, .L_02008d28
    str r4, [r1]
    bl OSi_SendToPxi
    ldr r0, .L_02008d2c
    ldr r1, .L_02008d30
    sub r0, r0, r1
    mov sp, r0
    bl OSi_DoResetSystem
    ldmfd sp!, {r4, pc}
.L_02008d08:
    .word 0x027ffc40
.L_02008d0c:
    .word 0x00000000
.L_02008d10:
    .word 0x00000001
.L_02008d14:
    .word 0x00000002
.L_02008d18:
    .word 0x00000003
.L_02008d1c:
    .word 0x00040000
.L_02008d20:
    .word 0xffffffff
.L_02008d24:
    .word 0x027ffc20
.L_02008d28:
    .word 0x00000010
.L_02008d2c:
    .word 0x027e3f80
.L_02008d30:
    .word 0x00000400
    .size OS_ResetSystem, .-OS_ResetSystem
