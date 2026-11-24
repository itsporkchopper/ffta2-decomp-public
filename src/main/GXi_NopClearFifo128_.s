; GXi_NopClearFifo128_: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .global GXi_NopClearFifo128_
    .type GXi_NopClearFifo128_, @function
    .arm
GXi_NopClearFifo128_:
    mov r1, #0x0
    mov r2, #0x0
    mov r3, #0x0
    mov r12, #0x0
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    stmia r0, {r1-r3, r12}
    bx lr
    .size GXi_NopClearFifo128_, .-GXi_NopClearFifo128_
