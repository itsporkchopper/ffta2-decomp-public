; OS_DisableInterrupts_IrqAndFiq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_DisableInterrupts_IrqAndFiq
    .type OS_DisableInterrupts_IrqAndFiq, @function
    .arm
OS_DisableInterrupts_IrqAndFiq:
    mrs r0, cpsr
    orr r1, r0, #0xc0
    msr cpsr_c, r1
    and r0, r0, #0xc0
    bx lr
    .size OS_DisableInterrupts_IrqAndFiq, .-OS_DisableInterrupts_IrqAndFiq
