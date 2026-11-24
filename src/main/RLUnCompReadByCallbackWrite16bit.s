; RLUnCompReadByCallbackWrite16bit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global RLUnCompReadByCallbackWrite16bit
    .type RLUnCompReadByCallbackWrite16bit, @function
    .short 0x3f4e ; original padding before the function
    .thumb
RLUnCompReadByCallbackWrite16bit:
    swi 0x15
    bx lr
    .size RLUnCompReadByCallbackWrite16bit, .-RLUnCompReadByCallbackWrite16bit
    .short 0xcf73 ; original padding after the function
