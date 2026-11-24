; OS_DisableInterrupts: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_DisableInterrupts
    .type OS_DisableInterrupts, @function
    .arm
OS_DisableInterrupts:
    mrs r0, cpsr
    orr r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
    .size OS_DisableInterrupts, .-OS_DisableInterrupts
