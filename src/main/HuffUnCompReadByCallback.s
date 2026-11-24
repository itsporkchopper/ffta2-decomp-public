; HuffUnCompReadByCallback: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global HuffUnCompReadByCallback
    .type HuffUnCompReadByCallback, @function
    .short 0x22ef ; original padding before the function
    .thumb
HuffUnCompReadByCallback:
    swi 0x13
    bx lr
    .size HuffUnCompReadByCallback, .-HuffUnCompReadByCallback
    .short 0x89a1 ; original padding after the function
