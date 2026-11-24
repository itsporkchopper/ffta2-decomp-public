; Div: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global Div
    .type Div, @function
    .short 0x015e ; original padding before the function
    .thumb
Div:
    swi 0x9
    bx lr
    .size Div, .-Div
    .short 0x00c7 ; original padding after the function
