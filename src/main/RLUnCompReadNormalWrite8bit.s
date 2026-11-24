; RLUnCompReadNormalWrite8bit: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global RLUnCompReadNormalWrite8bit
    .type RLUnCompReadNormalWrite8bit, @function
    .thumb
RLUnCompReadNormalWrite8bit:
    swi 0x14
    bx lr
    .size RLUnCompReadNormalWrite8bit, .-RLUnCompReadNormalWrite8bit
