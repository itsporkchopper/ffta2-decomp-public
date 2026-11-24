; GetCRC16: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global GetCRC16
    .type GetCRC16, @function
    .short 0xf425 ; original padding before the function
    .thumb
GetCRC16:
    swi 0xe
    bx lr
    .size GetCRC16, .-GetCRC16
    .short 0x03fa ; original padding after the function
