; IsDebugger: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global IsDebugger
    .type IsDebugger, @function
    .short 0x77c3 ; original padding before the function
    .thumb
IsDebugger:
    swi 0xf
    bx lr
    .size IsDebugger, .-IsDebugger
    .short 0x188d ; original padding after the function
