; CpuFastSet: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global CpuFastSet
    .type CpuFastSet, @function
    .short 0xb10e ; original padding before the function
    .thumb
CpuFastSet:
    swi 0xc
    bx lr
    .size CpuFastSet, .-CpuFastSet
    .short 0x0ee0 ; original padding after the function
