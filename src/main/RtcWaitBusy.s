; RtcWaitBusy: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern gRtcRequestLockWaitBase
    .global RtcWaitBusy
    .type RtcWaitBusy, @function
    .arm
RtcWaitBusy:
    ldr r12, .L_0200f1c0
.L_0200f1b0:
    ldr r0, [r12]
    cmp r0, #0x1
    beq .L_0200f1b0
    bx lr
.L_0200f1c0:
    .word gRtcRequestLockWaitBase
    .size RtcWaitBusy, .-RtcWaitBusy
