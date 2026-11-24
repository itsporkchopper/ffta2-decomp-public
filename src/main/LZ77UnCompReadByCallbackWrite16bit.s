; LZ77UnCompReadByCallbackWrite16bit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global LZ77UnCompReadByCallbackWrite16bit
    .type LZ77UnCompReadByCallbackWrite16bit, @function
    .short 0x98f8 ; original padding before the function
    .thumb
LZ77UnCompReadByCallbackWrite16bit:
    swi 0x12
    bx lr
    .size LZ77UnCompReadByCallbackWrite16bit, .-LZ77UnCompReadByCallbackWrite16bit
    .short 0x1635 ; original padding after the function
