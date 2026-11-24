; OS_SpinWait: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global OS_SpinWait
    .type OS_SpinWait, @function
    .arm
OS_SpinWait:
    subs r0, r0, #0x4
    bcs OS_SpinWait
    bx lr
    .size OS_SpinWait, .-OS_SpinWait
