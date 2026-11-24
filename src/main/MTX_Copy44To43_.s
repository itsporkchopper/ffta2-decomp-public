; MTX_Copy44To43_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global MTX_Copy44To43_
    .type MTX_Copy44To43_, @function
    .arm
MTX_Copy44To43_:
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    ldmia r0!, {r2, r3, r12}
    add r0, r0, #0x4
    stmia r1!, {r2, r3, r12}
    bx lr
    .size MTX_Copy44To43_, .-MTX_Copy44To43_
