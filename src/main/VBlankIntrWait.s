; VBlankIntrWait: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global VBlankIntrWait
    .type VBlankIntrWait, @function
    .thumb
VBlankIntrWait:
    mov r2, #0x0
    swi 0x5
    bx lr
    .size VBlankIntrWait, .-VBlankIntrWait
    .short 0x2ce9 ; original padding after the function
