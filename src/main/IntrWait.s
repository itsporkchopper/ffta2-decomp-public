; IntrWait: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global IntrWait
    .type IntrWait, @function
    .thumb
IntrWait:
    swi 0x4
    bx lr
    .size IntrWait, .-IntrWait
