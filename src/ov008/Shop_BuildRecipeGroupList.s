; Shop_BuildRecipeGroupList: hand-written assembly in the original; generated from the ROM by tools/asmsrc.py gen, do not edit.
    .text
    .extern MATH_QSort
    .extern MI_CpuFill8
    .extern Mem_AllocSigned
    .extern Mem_FreeThunk
    .extern gShop
    .extern UiList_ConfigureGrid
    .extern UiList_GetVisibleRowCount
    .extern UiList_SetScrollAndSelection
    .extern Shop_GetRecipeGroupData
    .extern ItemRecipe_GetData
    .extern SaveData_GetFlag
    .extern EventScript_GetSavedEventState
    .extern Inventory_FindEntry
    .extern ItemMenu_GetItemListingFlag
    .extern Shop_RequestRecipeGroupHelpRefresh
    .extern Shop_CompareRecipeGroupsForDisplay
    .global Shop_BuildRecipeGroupList
    .type Shop_BuildRecipeGroupList, @function
    .arm
Shop_BuildRecipeGroupList:
    stmfd sp!, {r3-r11, lr}
    sub sp, sp, #0x20
    add r2, sp, #0xc
    mov r1, #0x0
    strh r1, [r2]
    strh r1, [r2, #0x2]
    strh r1, [r2, #0x4]
    strh r1, [r2, #0x6]
    strh r1, [r2, #0x8]
    strh r1, [r2, #0xa]
    strh r1, [r2, #0xc]
    strh r1, [r2, #0xe]
    strh r1, [r2, #0x10]
    strh r1, [r2, #0x12]
    str r0, [sp, #0x4]
    bl EventScript_GetSavedEventState
    str r0, [sp, #0x8]
    mov r4, #0x0
    ldr r5, .L_021348b4
    b .L_02134310
.L_021342ec:
    add r0, r4, #0xaf
    add r0, r0, #0x100
    mov r0, r0, lsl #16
    mov r0, r0, lsr #16
    bl Inventory_FindEntry
    ldr r1, [r5]
    add r1, r1, r4, lsl #2
    str r0, [r1, #0x4]
    add r4, r4, #0x1
.L_02134310:
    cmp r4, #0xcc
    blt .L_021342ec
    ldr r0, .L_021348b4
    ldr r2, .L_021348b8
    ldr r0, [r0]
    mov r1, #0x0
    add r0, r0, #0x334
    bl MI_CpuFill8
    ldr r0, .L_021348b4
    mov r4, #0x0
    ldr r0, [r0]
    add r0, r0, #0x1000
    strb r4, [r0, #0x714]
    b .L_021346dc
.L_02134348:
    mov r0, r4
    mov r6, #0x1
    bl Shop_GetRecipeGroupData
    movs r10, r0
    beq .L_021346d8
    ldrh r1, [r10]
    cmp r1, #0x0
    beq .L_02134374
    ldr r0, [sp, #0x8]
    cmp r1, r0
    bhi .L_021346d8
.L_02134374:
    ldrh r0, [r10, #0x2]
    cmp r0, #0x0
    beq .L_0213438c
    bl SaveData_GetFlag
    cmp r0, #0x0
    beq .L_021346d8
.L_0213438c:
    ldrh r0, [r10, #0x4]
    mov r5, #0x0
    add r9, sp, #0xc
    strh r0, [sp, #0xc]
    ldrh r0, [r10, #0x8]
    ldr r8, .L_021348b4
    ldr r7, .L_021348bc
    strh r0, [sp, #0xe]
    ldrh r0, [r10, #0xc]
    strh r0, [sp, #0x10]
    ldrh r0, [r10, #0x10]
    strh r0, [sp, #0x12]
    ldrh r0, [r10, #0x14]
    strh r0, [sp, #0x14]
    ldrh r0, [r10, #0x18]
    strh r0, [sp, #0x16]
    ldrh r0, [r10, #0x1c]
    strh r0, [sp, #0x18]
    ldrh r0, [r10, #0x20]
    strh r0, [sp, #0x1a]
    ldrh r0, [r10, #0x24]
    strh r0, [sp, #0x1c]
    ldrh r0, [r10, #0x28]
    strh r0, [sp, #0x1e]
    b .L_021344f8
.L_021343f0:
    mov r0, r5, lsl #1
    ldrh r0, [r9, r0]
    cmp r0, #0x0
    beq .L_021344f4
    bl ItemRecipe_GetData
    cmp r0, #0x0
    beq .L_021344f4
    ldrh r2, [r0]
    ldrh r1, [r0, #0x2]
    ldrh r0, [r0, #0x4]
    cmp r2, #0x0
    beq .L_02134444
    ldr r3, [r8]
    add r2, r2, r7
    add r2, r3, r2, lsl #2
    ldr r2, [r2, #0x4]
    cmp r2, #0x0
    beq .L_02134444
    ldrsb r2, [r2, #0x3]
    cmp r2, #0x0
    bgt .L_0213449c
.L_02134444:
    cmp r1, #0x0
    beq .L_02134470
    ldr r2, [r8]
    add r1, r1, r7
    add r1, r2, r1, lsl #2
    ldr r1, [r1, #0x4]
    cmp r1, #0x0
    beq .L_02134470
    ldrsb r1, [r1, #0x3]
    cmp r1, #0x0
    bgt .L_0213449c
.L_02134470:
    cmp r0, #0x0
    beq .L_021344f4
    ldr r1, [r8]
    add r0, r0, r7
    add r0, r1, r0, lsl #2
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    beq .L_021344f4
    ldrsb r0, [r0, #0x3]
    cmp r0, #0x0
    ble .L_021344f4
.L_0213449c:
    cmp r6, #0x0
    beq .L_021344f4
    ldr r2, .L_021348b4
    mov r1, #0x30
    ldr r5, [r2]
    mov r6, #0x0
    add r0, r5, #0x1000
    ldrb r3, [r0, #0x714]
    mla r0, r3, r1, r5
    add r0, r0, #0x300
    strh r4, [r0, #0x34]
    ldr r5, [r2]
    add r0, r5, #0x1000
    ldrb r3, [r0, #0x714]
    mla r0, r3, r1, r5
    str r10, [r0, #0x338]
    ldr r0, [r2]
    add r0, r0, #0x1000
    ldrb r1, [r0, #0x714]
    add r1, r1, #0x1
    strb r1, [r0, #0x714]
    b .L_02134500
.L_021344f4:
    add r5, r5, #0x1
.L_021344f8:
    cmp r5, #0xa
    blt .L_021343f0
.L_02134500:
    cmp r6, #0x0
    bne .L_021346d8
    mov r5, #0x0
    mov r10, #0x1
    mov r11, #0x2
    add r9, sp, #0xc
    ldr r8, .L_021348b4
    ldr r7, .L_021348bc
    b .L_0213461c
.L_02134524:
    ldr r1, [r8]
    mov r2, r5, lsl #1
    add r0, r1, #0x1000
    ldrb r3, [r0, #0x714]
    ldrh r0, [r9, r2]
    add r1, r1, #0x334
    sub r3, r3, #0x1
    mov r2, #0x30
    mla r6, r3, r2, r1
    cmp r0, #0x0
    beq .L_02134618
    bl ItemRecipe_GetData
    cmp r0, #0x0
    beq .L_02134618
    add r1, r6, r5, lsl #2
    str r10, [r1, #0x8]
    ldrh r2, [r0]
    ldrh r1, [r0, #0x2]
    ldrh r0, [r0, #0x4]
    cmp r2, #0x0
    beq .L_0213459c
    add r2, r2, r7
    ldr r3, [r8]
    add r2, r3, r2, lsl #2
    ldr r2, [r2, #0x4]
    cmp r2, #0x0
    beq .L_021345fc
    ldrsb r2, [r2, #0x3]
    cmp r2, #0x0
    ble .L_021345fc
.L_0213459c:
    cmp r1, #0x0
    beq .L_021345c8
    add r1, r1, r7
    ldr r2, [r8]
    add r1, r2, r1, lsl #2
    ldr r1, [r1, #0x4]
    cmp r1, #0x0
    beq .L_021345fc
    ldrsb r1, [r1, #0x3]
    cmp r1, #0x0
    ble .L_021345fc
.L_021345c8:
    cmp r0, #0x0
    beq .L_021345f4
    ldr r1, [r8]
    add r0, r0, r7
    add r0, r1, r0, lsl #2
    ldr r0, [r0, #0x4]
    cmp r0, #0x0
    beq .L_021345fc
    ldrsb r0, [r0, #0x3]
    cmp r0, #0x0
    ble .L_021345fc
.L_021345f4:
    add r0, r6, r5, lsl #2
    str r11, [r0, #0x8]
.L_021345fc:
    mov r0, r5, lsl #1
    ldrh r0, [r9, r0]
    bl ItemMenu_GetItemListingFlag
    cmp r0, #0x0
    addne r1, r6, r5, lsl #2
    movne r0, #0x3
    strne r0, [r1, #0x8]
.L_02134618:
    add r5, r5, #0x1
.L_0213461c:
    cmp r5, #0xa
    blt .L_02134524
    ldr r0, .L_021348b4
    mov r5, #0x0
    ldr r6, [r0]
    mov r1, #0x30
    add r0, r6, #0x1000
    b .L_02134660
.L_0213463c:
    ldrb r2, [r0, #0x714]
    sub r3, r2, #0x1
    mla r2, r3, r1, r6
    add r2, r2, r5, lsl #2
    ldr r2, [r2, #0x33c]
    cmp r2, #0x0
    cmpne r2, #0x3
    bne .L_02134668
    add r5, r5, #0x1
.L_02134660:
    cmp r5, #0xa
    blt .L_0213463c
.L_02134668:
    cmp r5, #0xa
    bne .L_021346bc
    ldr r3, .L_021348b4
    ldr r1, [r3]
    add r0, r1, #0x1800
    ldrh r0, [r0, #0xbc]
    cmp r4, r0
    beq .L_021346d8
    add r0, r1, #0x1000
    ldrb r5, [r0, #0x714]
    mov r2, #0x30
    mov r1, #0x0
    sub r5, r5, #0x1
    strb r5, [r0, #0x714]
    ldr r5, [r3]
    add r0, r5, #0x1000
    ldrb r3, [r0, #0x714]
    add r0, r5, #0x334
    mla r0, r3, r2, r0
    bl MI_CpuFill8
    b .L_021346d8
.L_021346bc:
    ldr r0, .L_021348b4
    ldr r0, [r0]
    add r0, r0, #0x1800
    ldrh r1, [r0, #0xbc]
    cmp r4, r1
    moveq r1, #0x0
    streqh r1, [r0, #0xbc]
.L_021346d8:
    add r4, r4, #0x1
.L_021346dc:
    cmp r4, #0x6a
    blt .L_02134348
    ldr r0, .L_021348b4
    ldr r0, [r0]
    add r0, r0, #0x1000
    ldrb r1, [r0, #0x714]
    mov r0, r1
    clz r0, r0
    rsb r0, r0, #0x1f
    cmp r0, #0x0
    bgt .L_02134710
    mov r1, #0x4
    b .L_02134724
.L_02134710:
    clz r1, r1
    rsb r0, r1, #0x1f
    add r0, r0, #0x1
    mov r0, r0, lsl #2
    mov r1, r0, lsl #1
.L_02134724:
    mov r0, #0x5
    bl Mem_AllocSigned
    mov r4, r0
    ldr r0, .L_021348b4
    str r4, [sp]
    ldr r2, [r0]
    ldr r3, .L_021348c0
    add r0, r2, #0x1000
    ldrb r1, [r0, #0x714]
    add r0, r2, #0x334
    mov r2, #0x30
    bl MATH_QSort
    mov r0, r4
    bl Mem_FreeThunk
    ldr r1, .L_021348b4
    ldr r0, [sp, #0x4]
    ldr r2, [r1]
    ldr r0, [r0, #0x88]
    add r2, r2, #0x1000
    ldrsh r1, [r0, #0x9e]
    ldrb r2, [r2, #0x714]
    mov r3, #0x0
    bl UiList_ConfigureGrid
    ldr r1, .L_021348b4
    ldr r6, [r1]
    add r3, r6, #0x1700
    ldrh r0, [r3, #0x18]
    cmp r0, #0x0
    beq .L_02134814
    mov r4, #0x0
    add r0, r6, #0x1000
    mov r1, #0x30
    b .L_021347cc
.L_021347a8:
    mla r2, r4, r1, r6
    add r2, r2, #0x300
    ldrh r5, [r3, #0x18]
    ldrh r2, [r2, #0x34]
    cmp r5, r2
    addeq r0, r6, #0x1000
    streqb r4, [r0, #0x715]
    beq .L_021347d8
    add r4, r4, #0x1
.L_021347cc:
    ldrb r2, [r0, #0x714]
    cmp r4, r2
    blt .L_021347a8
.L_021347d8:
    ldr r1, .L_021348b4
    ldr r0, [r1]
    add r0, r0, #0x1000
    ldrb r2, [r0, #0x714]
    cmp r4, r2
    bne .L_0213482c
    mov r2, #0x0
    strb r2, [r0, #0x715]
    ldr r0, [r1]
    add r0, r0, #0x1000
    strb r2, [r0, #0x716]
    ldr r0, [r1]
    add r0, r0, #0x1700
    strh r2, [r0, #0x18]
    b .L_0213482c
.L_02134814:
    add r0, r6, #0x1000
    mov r2, #0x0
    strb r2, [r0, #0x715]
    ldr r0, [r1]
    add r0, r0, #0x1000
    strb r2, [r0, #0x716]
.L_0213482c:
    ldr r0, [sp, #0x4]
    ldr r0, [r0, #0x88]
    bl UiList_GetVisibleRowCount
    ldr r1, .L_021348b4
    ldr r1, [r1]
    add r1, r1, #0x1000
    ldrb r2, [r1, #0x714]
    ldrb r1, [r1, #0x716]
    sub r0, r2, r0
    cmp r1, r0
    ble .L_0213487c
    ldr r0, [sp, #0x4]
    ldr r0, [r0, #0x88]
    bl UiList_GetVisibleRowCount
    ldr r1, .L_021348b4
    ldr r1, [r1]
    add r1, r1, #0x1000
    ldrb r2, [r1, #0x714]
    sub r0, r2, r0
    strb r0, [r1, #0x716]
.L_0213487c:
    ldr r1, .L_021348b4
    ldr r0, [sp, #0x4]
    ldr r1, [r1]
    ldr r0, [r0, #0x88]
    add r2, r1, #0x1000
    ldrb r1, [r2, #0x716]
    ldrb r2, [r2, #0x715]
    mov r3, #0x0
    bl UiList_SetScrollAndSelection
    ldr r0, [sp, #0x4]
    ldr r0, [r0, #0x80]
    bl Shop_RequestRecipeGroupHelpRefresh
    add sp, sp, #0x20
    ldmfd sp!, {r3-r11, pc}
.L_021348b4:
    .word gShop
.L_021348b8:
    .word 0x000013e0
.L_021348bc:
    .word 0xfffffe51
.L_021348c0:
    .word Shop_CompareRecipeGroupsForDisplay
    .size Shop_BuildRecipeGroupList, .-Shop_BuildRecipeGroupList
