; OS_RestoreInterrupts_IrqAndFiq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_RestoreInterrupts_IrqAndFiq
    .type OS_RestoreInterrupts_IrqAndFiq, @function
    .arm
OS_RestoreInterrupts_IrqAndFiq:
    mrs r1, cpsr
    bic r2, r1, #0xc0
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #0xc0
    bx lr
    .size OS_RestoreInterrupts_IrqAndFiq, .-OS_RestoreInterrupts_IrqAndFiq
