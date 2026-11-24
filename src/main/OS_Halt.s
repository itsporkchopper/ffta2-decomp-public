; OS_Halt: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_Halt
    .type OS_Halt, @function
    .arm
OS_Halt:
    mov r0, #0x0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
    .size OS_Halt, .-OS_Halt
