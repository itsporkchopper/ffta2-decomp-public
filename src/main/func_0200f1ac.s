; func_0200f1ac: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern data_02120a78
    .global func_0200f1ac
    .type func_0200f1ac, @function
    .arm
func_0200f1ac:
    ldr r12, .L_0200f1c0
.L_0200f1b0:
    ldr r0, [r12]
    cmp r0, #0x1
    beq .L_0200f1b0
    bx lr
.L_0200f1c0:
    .word data_02120a78
    .size func_0200f1ac, .-func_0200f1ac
