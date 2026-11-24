; CpuSet: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global CpuSet
    .type CpuSet, @function
    .short 0x1445 ; original padding before the function
    .thumb
CpuSet:
    swi 0xb
    bx lr
    .size CpuSet, .-CpuSet
    .short 0xe059 ; original padding after the function
