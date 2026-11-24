; OS_EnableInterrupts: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_EnableInterrupts
    .type OS_EnableInterrupts, @function
    .arm
OS_EnableInterrupts:
    mrs r0, cpsr
    bic r1, r0, #0x80
    msr cpsr_c, r1
    and r0, r0, #0x80
    bx lr
    .size OS_EnableInterrupts, .-OS_EnableInterrupts
