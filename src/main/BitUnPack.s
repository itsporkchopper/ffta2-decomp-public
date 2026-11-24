; BitUnPack: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global BitUnPack
    .type BitUnPack, @function
    .short 0x53b4 ; original padding before the function
    .thumb
BitUnPack:
    swi 0x10
    bx lr
    .size BitUnPack, .-BitUnPack
    .short 0xe785 ; original padding after the function
