; MI_SwapWord: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MI_SwapWord
    .type MI_SwapWord, @function
    .arm
MI_SwapWord:
    swp r0, r0, [r1]
    bx lr
    .size MI_SwapWord, .-MI_SwapWord
