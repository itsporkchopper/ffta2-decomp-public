; OSi_WaitVCount0: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OSi_WaitVCount0
    .type OSi_WaitVCount0, @function
    .arm
OSi_WaitVCount0:
    mov r12, #0x4000000
    ldr r1, [r12, #0x208]
    str r12, [r12, #0x208]
.L_02007be0:
    ldrh r0, [r12, #0x6]
    cmp r0, #0x0
    bne .L_02007be0
    str r1, [r12, #0x208]
    bx lr
    .size OSi_WaitVCount0, .-OSi_WaitVCount0
