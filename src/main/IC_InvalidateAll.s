; IC_InvalidateAll: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global IC_InvalidateAll
    .type IC_InvalidateAll, @function
    .arm
IC_InvalidateAll:
    mov r0, #0x0
    mcr p15, 0, r0, c7, c5, 0
    bx lr
    .size IC_InvalidateAll, .-IC_InvalidateAll
