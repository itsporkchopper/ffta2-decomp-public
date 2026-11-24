; WaitByLoop: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global WaitByLoop
    .type WaitByLoop, @function
    .short 0x0b2d ; original padding before the function
    .thumb
WaitByLoop:
    swi 0x3
    bx lr
    .size WaitByLoop, .-WaitByLoop
    .short 0xe8a1 ; original padding after the function
