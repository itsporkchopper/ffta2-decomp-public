; OS_GetCpsrIrq: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_GetCpsrIrq
    .type OS_GetCpsrIrq, @function
    .arm
OS_GetCpsrIrq:
    mrs r0, cpsr
    and r0, r0, #0x80
    bx lr
    .size OS_GetCpsrIrq, .-OS_GetCpsrIrq
