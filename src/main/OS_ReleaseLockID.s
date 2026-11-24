; OS_ReleaseLockID: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_ReleaseLockID
    .type OS_ReleaseLockID, @function
    .arm
OS_ReleaseLockID:
    ldr r3, .L_02006be4
    cmp r0, #0x60
    bpl .L_02006bb0
    b .L_02006bb4
.L_02006bb0:
    add r3, r3, #0x4
.L_02006bb4:
    bpl .L_02006bbc
    b .L_02006bc0
.L_02006bbc:
    sub r0, r0, #0x60
.L_02006bc0:
    bmi .L_02006bc8
    b .L_02006bcc
.L_02006bc8:
    sub r0, r0, #0x40
.L_02006bcc:
    mov r1, #0x80000000
    mov r1, r1, lsr r0
    ldr r2, [r3]
    orr r2, r2, r1
    str r2, [r3]
    bx lr
.L_02006be4:
    .word 0x027fffb0
    .size OS_ReleaseLockID, .-OS_ReleaseLockID
