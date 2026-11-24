; LZ77UnCompReadNormalWrite8bit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global LZ77UnCompReadNormalWrite8bit
    .type LZ77UnCompReadNormalWrite8bit, @function
    .thumb
LZ77UnCompReadNormalWrite8bit:
    swi 0x11
    bx lr
    .size LZ77UnCompReadNormalWrite8bit, .-LZ77UnCompReadNormalWrite8bit
