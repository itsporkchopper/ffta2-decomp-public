; ItemMenu_SortItemIds: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern MATH_QSort
    .extern Mem_AllocSigned
    .extern Mem_FreeThunk
    .extern ItemMenu_CompareItemRowIndicatorCodeAndId
    .global ItemMenu_SortItemIds
    .type ItemMenu_SortItemIds, @function
    .arm
ItemMenu_SortItemIds:
    stmfd sp!, {r3-r6, lr}
    sub sp, sp, #0x4
    mov r4, r1
    mov r1, r4
    mov r5, r0
    clz r1, r1
    rsb r0, r1, #0x1f
    cmp r0, #0x0
    bgt .L_0210accc
    mov r1, #0x4
    b .L_0210ace4
.L_0210accc:
    mov r0, r4
    clz r0, r0
    rsb r0, r0, #0x1f
    add r0, r0, #0x1
    mov r0, r0, lsl #2
    mov r1, r0, lsl #1
.L_0210ace4:
    mov r0, #0x5
    bl Mem_AllocSigned
    mov r6, r0
    ldr r3, .L_0210ad18
    mov r0, r5
    mov r1, r4
    mov r2, #0x2
    str r6, [sp]
    bl MATH_QSort
    mov r0, r6
    bl Mem_FreeThunk
    add sp, sp, #0x4
    ldmfd sp!, {r3-r6, pc}
.L_0210ad18:
    .word ItemMenu_CompareItemRowIndicatorCodeAndId
    .size ItemMenu_SortItemIds, .-ItemMenu_SortItemIds
