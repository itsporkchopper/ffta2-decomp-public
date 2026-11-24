; OS_RestoreInterrupts: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_RestoreInterrupts
    .type OS_RestoreInterrupts, @function
    .arm
OS_RestoreInterrupts:
    mrs r1, cpsr
    bic r2, r1, #0x80
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0x80
    bx lr
    .size OS_RestoreInterrupts, .-OS_RestoreInterrupts
