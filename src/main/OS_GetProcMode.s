; OS_GetProcMode: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_GetProcMode
    .type OS_GetProcMode, @function
    .arm
OS_GetProcMode:
    mrs r0, cpsr
    and r0, r0, #0x1f
    bx lr
    .size OS_GetProcMode, .-OS_GetProcMode
