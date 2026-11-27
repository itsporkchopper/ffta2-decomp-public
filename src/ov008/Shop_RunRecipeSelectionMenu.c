#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(u32 a);
} ShopRecipeTaskAccess;

typedef struct {
    u8 pad[0x80];
    u32 helpWindow;
    u32 pad84;
    u32 list;
} ShopRecipeGroupWindowLinkAccess;

typedef struct {
    u8 pad[0x84];
    u8 f84_0 : 1;
    u8 pad85[0x47];
    u16 itemId;
} ShopItemHelpWindowAccess;

typedef struct {
    u8 pad[0x7c];
    u32 peerWindow;
    u32 w80;
} ShopLinkedHelpWindowAccess;

typedef struct {
    u8 eventKind;
    u8 pad1;
    u16 groupCode;
    u16 itemId;
    u16 h6;
} ShopItemSelectionEventAccess;

typedef struct {
    u16 recipeGroupId;
    u16 pad;
    u32 w4;
    s32 optionStates[10];
} ShopRecipeGroupRecordAccess;

typedef struct {
    u32 state;
    u8 pad4[0x1714 - 4];
    u8 recipeGroupCount, selectedRecipeGroupIndex, pad1716, groupCloseRequested;
    u8 pad1718[0x18b2 - 0x1718];
    u8 flag18b2, ingredientChoiceCount, selectedChoiceIndex;
    s8 selectedIngredientSlot;
    u8 ingredientGroupCodes[3];
    u8 pad18b9;
    u16 pendingItemId, previousRecipeGroupId, pad18be;
} ShopRecipeRuntimeAccess;
extern ShopRecipeRuntimeAccess *gShop;
#define G ((u8 *)gShop)
#define ENT(i) ((ShopRecipeGroupRecordAccess *)(G + 0x334))[i]

extern s32 Msg_LoadGroup(u32 a, s32 b, u32 c);
extern u32 MsgGroup_PollAllPendingLoads(void);
extern u32 Sound_HasCommonBank(u32 a);
extern void Sound_RequestCommonBanks(u32 a);
extern u32 Sound_FinishCommonBankLoads(u32 a);
extern u8 *ResourceHeap_Alloc(u32 a, u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern ShopRecipeGroupWindowLinkAccess *UiObj_Create(u32 a, u32 b, void *fn, u32 d);
extern void Shop_BuildRecipeGroupList(ShopRecipeGroupWindowLinkAccess *w);
extern u32 SaveData_GetFlag(u32 a);
extern void MenuTransition_Start(u32 a, ShopRecipeTaskAccess *o);
extern void Shop_SetPreviewRecipeGroup(u32 a);
extern void MenuText_ShowModalMessage(ShopRecipeTaskAccess *o, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UiObj_SetHitTestEnabled(u32 a, u32 b);
extern u32 UiObj_TestRegistryAbsence(void *p);
extern void UiObj_RequestDestroy(void *p);
extern void Shop_BeginSubDisplayPreviewTransition(u32 a);
extern u32 Shop_IsPreviewScrollStopped(void);
extern void Shop_BuildRecipeIngredientChoices(void);
extern void ItemSelect_SetSelectionConfirmationSuppressed(u32 a);
extern void ItemSelect_SetCategoryFilterBit(void *p, u32 a);
extern void ItemSelect_ClearCategoryFilterBit(void *p, u32 a);
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern void *ItemSelect_CreateWindow(u32 a, void *p);
extern void Shop_UpdateRecipeIngredientSelectability(void *p);
extern void ItemSelect_SetWindowInputEnabled(void *p, u32 a);
extern u32 ItemSelect_IsReady(void *p);
extern void Shop_SetPreviewIngredientSlot(s32 a);
extern u32 ItemSelect_TryConsumeResult(void *p, void *ev);
extern void Shop_RequestWindowDestroyAndWait(void **p, ShopRecipeTaskAccess *o);
extern u32 Shop_CloseItemSelector(ShopRecipeTaskAccess *o, void *h);
extern void Shop_UpdateRecipeSelectionTextBrightness(void);
extern u32 Shop_GetPreviewIngredientBySlot(u32 a);
extern void Shop_SetPreviewIngredient(void *p, u32 a);
extern u32 MenuText_OpenMessageWindow(u32 a, u32 b, u32 c, u32 d);
extern u32 Shop_WaitForChoiceConfirmation(ShopRecipeTaskAccess *o, u32 h);
extern u32 Obj_GetStateById(u32 h);
extern void Obj_DestroyById(u32 *h);
extern void SaveData_SetFlag(u32 a, u32 b);
extern void MenuTransition_SetCompletionHold(u32 a);
extern void MenuTransition_SetBlackFadeEnabled(u32 a);
extern void ItemInfo_SetItem(u32 a);
extern void ItemMenu_SetItemListingFlag(u32 a, u32 b);
extern void ItemMenu_SetEquipmentRowIndicatorFlag(u32 a, u32 b);
extern void Shop_RequestSelectedIngredientDecrements(void);
extern u32 Text_LoadInlineItemIcon(u32 a, u32 b);
extern void Text_SetPrimaryArgument(u32 a);
extern void Sound_PlayMenuExtEffect(u32 a);
extern void Obj_TranslateById(u32 h, u32 a, u32 b);
extern void Obj_SetTextAdvanceInputSuppressedById(u32 h, u32 a);
extern ShopItemHelpWindowAccess *ItemMenu_CreateHelpPanel(void);
extern ShopLinkedHelpWindowAccess *ItemMenu_CreateItemListMessageHost(void);
extern void UiObj_ShowTree(void *p);
extern u32 MenuTransition_IsIdle(void);
extern void Text_ReleaseInlineItemIconResources(u32 a);
extern u32 Touch_GetFlags(void);
extern u32 Pad_GetPressed(void);
extern u32 UiTextPanel_GetTouchStateById(u32 a);
extern void Sound_PlayMenuEffect(u32 a);
extern void MsgGroup_Unload(u32 a);
extern void Sound_UnloadCommonBanks(u32 a);
extern void Shop_RunRecipeMenuExitSequence(ShopRecipeTaskAccess *o);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Shop_HandleRecipeGroupListMessage(void);
extern void Shop_HandleRecipeGroupHelpMessage(void);
extern void Shop_HandleRecipeSelectionTextMessage(void);

void Shop_RunRecipeSelectionMenu(ShopRecipeTaskAccess *task, void *helpWindow, s32 i, void *a)
{
    u8 buf[0x88];
    void *selectionTextWindow;
    ShopItemSelectionEventAccess selectionEvent;
    u32 exitPromptWindowId;
    u32 recipeConfirmationWindowId;
    u32 itemMessageWindowId;
    u32 initialTransitionPending;
    u32 unloadCommonBankOnExit;
    u32 confirmationPromptNeeded;
    u32 sp08;
    s32 recipeOptionIndex;
    s32 t;
    u32 touchFlags;
    u32 pressedKeys;
    u32 flag;
    ShopLinkedHelpWindowAccess *linkedHelpWindow;
    u32 selectionUpdatePerformed;

    unloadCommonBankOnExit = 0;
    initialTransitionPending = 1;
    selectionTextWindow = (void *)unloadCommonBankOnExit;
    Msg_LoadGroup(5, 0x35, 1);
    a = (void *)1;
    goto c0;
b0:
    task->yieldCallback((u32)a);
c0:
    if (MsgGroup_PollAllPendingLoads() == 0) goto b0;
    if (Sound_HasCommonBank(8) == 0) {
        unloadCommonBankOnExit = 1;
        Sound_RequestCommonBanks(8);
        i = 1;
        a = (void *)8;
        goto c1;
b1:
        task->yieldCallback(i);
c1:
        if (Sound_FinishCommonBankLoads((u32)a) == 0) goto b1;
    }
    gShop = (ShopRecipeRuntimeAccess *)ResourceHeap_Alloc(4, 0x18c0);
    MI_CpuFill8(G, 0, 0x18c0);
top:
    a = UiObj_Create(0, 0x244, Shop_HandleRecipeGroupListMessage, 0);
    helpWindow = UiObj_Create(0, 0x94, Shop_HandleRecipeGroupHelpMessage, 0);
    ((ShopRecipeGroupWindowLinkAccess *)a)->helpWindow = (u32)helpWindow;
    Shop_BuildRecipeGroupList((ShopRecipeGroupWindowLinkAccess *)a);
    if (SaveData_GetFlag(0x30) == 0 && gShop->flag18b2 == 0) {
        flag = 1;
        i = 0;
        goto c2;
b2:
        recipeOptionIndex = 0;
        goto c3;
b3:
        if (*(s32 *)(G + i * 0x30 + recipeOptionIndex * 4 + 0x33c) == 2) {
            flag = 0;
            goto d3;
        }
        recipeOptionIndex++;
c3:
        if (recipeOptionIndex < 10) goto b3;
d3:
        if (recipeOptionIndex < 10) goto e2;
        i++;
c2:
        if (i < ((volatile ShopRecipeRuntimeAccess *)gShop)->recipeGroupCount) goto b2;
e2:
        if (flag != 0) {
            gShop->flag18b2 = 1;
        }
    }
    if (initialTransitionPending != 0) {
        initialTransitionPending = 0;
        MenuTransition_Start(10, task);
    } else {
        Shop_SetPreviewRecipeGroup(ENT(gShop->selectedRecipeGroupIndex).recipeGroupId);
    }
    if (SaveData_GetFlag(0x45) == 0) {
        task->yieldCallback(10);
        MenuText_ShowModalMessage(task, ((ShopRecipeGroupWindowLinkAccess *)a)->list, 0xc362, 1, 0, 0);
        task->yieldCallback(10);
    }
    UiObj_SetHitTestEnabled(((ShopRecipeGroupWindowLinkAccess *)a)->list, 1);
loopA:
    confirmationPromptNeeded = 1;
    if (UiObj_TestRegistryAbsence(a) != 0 && UiObj_TestRegistryAbsence(helpWindow) != 0) goto done;
    if (SaveData_GetFlag(0x30) != 0 || gShop->flag18b2 != 0) {
        if (gShop->groupCloseRequested != 0) {
            UiObj_RequestDestroy(a);
            UiObj_RequestDestroy(helpWindow);
        }
    }
    if (gShop->state != 1) goto waitA;
    sp08 = 1;
    UiObj_RequestDestroy(a);
    UiObj_RequestDestroy(helpWindow);
    do {
        task->yieldCallback(1);
    } while (UiObj_TestRegistryAbsence(a) == 0 || UiObj_TestRegistryAbsence(helpWindow) == 0);
    Shop_BeginSubDisplayPreviewTransition(1);
c5:
    if (Shop_IsPreviewScrollStopped() == 0) {
        task->yieldCallback(1);
        goto c5;
    }
    gShop->selectedChoiceIndex = 0;
    gShop->selectedIngredientSlot = 0;
    Shop_BuildRecipeIngredientChoices();
    ItemSelect_SetSelectionConfirmationSuppressed(0);
    MI_CpuFill8(buf, 0, 0x88);
    i = 0;
    goto c6;
b6:
    t = i + 1;
    if (gShop->ingredientGroupCodes[0] != t && gShop->ingredientGroupCodes[1] != t && gShop->ingredientGroupCodes[2] != t) {
        ItemSelect_ClearCategoryFilterBit(buf, (u8)t);
    } else {
        ItemSelect_SetCategoryFilterBit(buf, (u8)t);
    }
    i++;
c6:
    if (i < 8) goto b6;
    *(u16 *)buf = gShop->ingredientGroupCodes[0];
    *(u16 *)(buf + 2) = 0;
    a = ItemSelect_CreateWindow(ItemMenu_GetSharedLayoutResource(), buf);
    Shop_UpdateRecipeIngredientSelectability(a);
    ItemSelect_SetWindowInputEnabled(a, 0);
    if (selectionTextWindow == 0) {
        selectionTextWindow = UiObj_Create(0, 0x88, Shop_HandleRecipeSelectionTextMessage, 0);
    }
    goto c7;
b7:
    task->yieldCallback(1);
c7:
    if (ItemSelect_IsReady(a) == 0) goto b7;
    ItemSelect_SetWindowInputEnabled(a, 0);
    Shop_SetPreviewIngredientSlot(gShop->selectedIngredientSlot);
    if (SaveData_GetFlag(0x45) == 0) {
        task->yieldCallback(10);
        MenuText_ShowModalMessage(task, 0, 0xc363, 1, 0, 0);
        task->yieldCallback(10);
    }
    ItemSelect_SetWindowInputEnabled(a, 1);
mainloop:
    if (gShop->state == 0) {
        Shop_RequestWindowDestroyAndWait(&selectionTextWindow, task);
        goto restart;
    }
    selectionUpdatePerformed = 0;
    if (ItemSelect_TryConsumeResult(a, &selectionEvent) != 0) {
        switch (selectionEvent.eventKind) {
        case 1:
            Shop_SetPreviewIngredient(a, *(u16 *)(G + 0x1700 + 0x1a + gShop->selectedChoiceIndex * 2));
            if (sp08 != 0 && SaveData_GetFlag(0x45) == 0) {
                sp08 = selectionUpdatePerformed;
                ItemSelect_SetWindowInputEnabled(a, selectionUpdatePerformed);
                task->yieldCallback(0x1e);
                MenuText_ShowModalMessage(task, selectionUpdatePerformed, 0xc365, 1, selectionUpdatePerformed, selectionUpdatePerformed);
                task->yieldCallback(10);
                ItemSelect_SetWindowInputEnabled(a, 1);
            }
            selectionUpdatePerformed = 1;
            break;
        case 2:
            if (Shop_GetPreviewIngredientBySlot(selectionUpdatePerformed) == 0 && Shop_GetPreviewIngredientBySlot(1) == 0 && Shop_GetPreviewIngredientBySlot(2) == 0) {
                gShop->state = selectionUpdatePerformed;
                ItemSelect_SetWindowInputEnabled(a, selectionUpdatePerformed);
                break;
            }
            ItemSelect_SetWindowInputEnabled(a, 0);
            exitPromptWindowId = MenuText_OpenMessageWindow(0xc364, 1, 0, 0);
            if (Shop_WaitForChoiceConfirmation(task, exitPromptWindowId) != 0) {
                gShop->state = 0;
            }
            goto c8;
b8:
            task->yieldCallback(1);
c8:
            if (Obj_GetStateById(exitPromptWindowId) != 5) goto b8;
            Obj_DestroyById(&exitPromptWindowId);
            ItemSelect_SetWindowInputEnabled(a, 1);
            break;
        case 3:
            if (selectionEvent.groupCode == gShop->ingredientGroupCodes[0]) {
                gShop->selectedIngredientSlot = selectionUpdatePerformed;
            } else if (selectionEvent.groupCode == gShop->ingredientGroupCodes[1]) {
                gShop->selectedIngredientSlot = 1;
            } else if (selectionEvent.groupCode == gShop->ingredientGroupCodes[2]) {
                gShop->selectedIngredientSlot = 2;
            }
            Shop_BuildRecipeIngredientChoices();
            Shop_SetPreviewIngredientSlot(gShop->selectedIngredientSlot);
            Shop_UpdateRecipeIngredientSelectability(a);
            gShop->selectedChoiceIndex = 0;
            i = 0;
            goto c15;
b15:
            if (selectionEvent.itemId == *(u16 *)(G + 0x1700 + 0x1a + i * 2)) {
                gShop->selectedChoiceIndex = i;
                break;
            }
            i++;
c15:
            if (i < ((volatile ShopRecipeRuntimeAccess *)gShop)->ingredientChoiceCount) goto b15;
            i = 0;
            break;
        case 4:
            i = selectionUpdatePerformed;
            goto c16;
b16:
            if (selectionEvent.itemId == *(u16 *)(G + 0x1700 + 0x1a + i * 2)) {
                gShop->selectedChoiceIndex = i;
                break;
            }
            i++;
c16:
            if (i < ((volatile ShopRecipeRuntimeAccess *)gShop)->ingredientChoiceCount) goto b16;
            i = 0;
            break;
        }
    } else {
        touchFlags = Touch_GetFlags();
        pressedKeys = Pad_GetPressed();
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x4b) == 3) {
                pressedKeys = 0x800;
            }
        }
        if (pressedKeys & 0x800) {
            Shop_SetPreviewIngredient(a, 0);
        }
    }
    Shop_UpdateRecipeSelectionTextBrightness();
    if (gShop->pendingItemId == 0) {
        confirmationPromptNeeded = 1;
        goto endloop;
    }
    i = 0;
    t = *(u16 *)(G + 0x1700 + 0x1a + gShop->selectedChoiceIndex * 2);
    if (confirmationPromptNeeded == 0 && selectionUpdatePerformed != 0) {
        if (t == Shop_GetPreviewIngredientBySlot(i) || t == Shop_GetPreviewIngredientBySlot(1) || t == Shop_GetPreviewIngredientBySlot(2)) {
            confirmationPromptNeeded = 1;
        }
    }
    if (confirmationPromptNeeded != 0) {
        ItemSelect_SetWindowInputEnabled(a, 0);
        task->yieldCallback(10);
        recipeConfirmationWindowId = MenuText_OpenMessageWindow(0xc35d, 1, 0, 0);
        i = Shop_WaitForChoiceConfirmation(task, recipeConfirmationWindowId);
        goto c9;
b9:
        task->yieldCallback(1);
c9:
        if (Obj_GetStateById(recipeConfirmationWindowId) != 5) goto b9;
        Obj_DestroyById(&recipeConfirmationWindowId);
        ItemSelect_SetWindowInputEnabled(a, 1);
        confirmationPromptNeeded = 0;
    }
    if (i != 0) {
        i = 0;
        ItemSelect_SetWindowInputEnabled(a, i);
        SaveData_SetFlag(0x45, 1);
        Shop_RequestWindowDestroyAndWait(&selectionTextWindow, task);
        a = (void *)Shop_CloseItemSelector(task, a);
        MenuTransition_SetCompletionHold(1);
        MenuTransition_SetBlackFadeEnabled(i);
        ItemInfo_SetItem(gShop->pendingItemId);
        MenuTransition_Start(0xc, (ShopRecipeTaskAccess *)i);
        task->yieldCallback(0x3c);
        MenuTransition_SetCompletionHold(i);
        ItemMenu_SetItemListingFlag(gShop->pendingItemId, 1);
        ItemMenu_SetEquipmentRowIndicatorFlag(gShop->pendingItemId, 1);
        Shop_RequestSelectedIngredientDecrements();
        if (gShop->pendingItemId == 0xe5 || gShop->pendingItemId == 0xe3) {
            SaveData_SetFlag(0x2b, 1);
        }
        goto c10;
b10:
        task->yieldCallback(1);
c10:
        if (Text_LoadInlineItemIcon(gShop->pendingItemId, 0) == 0) goto b10;
        Text_SetPrimaryArgument(gShop->pendingItemId);
        Sound_PlayMenuExtEffect(0);
        itemMessageWindowId = MenuText_OpenMessageWindow(0xc35e, 0, -1, 0);
        Obj_TranslateById(itemMessageWindowId, 0, -0x20);
        Obj_SetTextAdvanceInputSuppressedById(itemMessageWindowId, 1);
        goto c11;
b11:
        task->yieldCallback(1);
c11:
        if (Obj_GetStateById(itemMessageWindowId) != 2) goto b11;
        helpWindow = ItemMenu_CreateHelpPanel();
        ((ShopItemHelpWindowAccess *)helpWindow)->f84_0 = 1;
        ((ShopItemHelpWindowAccess *)helpWindow)->itemId = gShop->pendingItemId;
        linkedHelpWindow = ItemMenu_CreateItemListMessageHost();
        *(u32 *)((u8 *)helpWindow + 0x80) = (u32)linkedHelpWindow;
        linkedHelpWindow->peerWindow = (u32)helpWindow;
        UiObj_ShowTree(helpWindow);
        goto c12;
b12:
        task->yieldCallback(1);
c12:
        if (MenuTransition_IsIdle() == 0) goto b12;
        Obj_SetTextAdvanceInputSuppressedById(itemMessageWindowId, 0);
        for (;;) {
            if (Obj_GetStateById(itemMessageWindowId) == 5) {
                Text_ReleaseInlineItemIconResources(0);
                Obj_DestroyById(&itemMessageWindowId);
                UiObj_RequestDestroy(helpWindow);
                UiObj_RequestDestroy(linkedHelpWindow);
                goto c13;
b13:
                task->yieldCallback(1);
c13:
                if (UiObj_TestRegistryAbsence(helpWindow) == 0 || UiObj_TestRegistryAbsence(linkedHelpWindow) == 0) goto b13;
                helpWindow = 0;
                break;
            }
            touchFlags = Touch_GetFlags();
            pressedKeys = Pad_GetPressed();
            if (touchFlags & 2) {
                if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                    pressedKeys = 0x100;
                }
            }
            if (pressedKeys & 0x300) {
                Sound_PlayMenuEffect(0x10);
                if (i == 0) {
                    i = 1;
                    MenuTransition_Start(7, task);
                } else {
                    i = 0;
                    MenuTransition_Start(8, task);
                }
            }
            task->yieldCallback(1);
        }
        if (i == 0) {
            MenuTransition_Start(0xd, task);
        } else {
            MenuTransition_Start(0xe, task);
        }
        gShop->flag18b2 = 1;
        gShop->state = 0;
        gShop->previousRecipeGroupId = ENT(gShop->selectedRecipeGroupIndex).recipeGroupId;
        gShop->pendingItemId = 0;
    }
endloop:
    task->yieldCallback(1);
    goto mainloop;
restart:
    Shop_BeginSubDisplayPreviewTransition(0);
    Shop_CloseItemSelector(task, a);
c14:
    if (Shop_IsPreviewScrollStopped() != 0) goto top;
    task->yieldCallback(1);
    goto c14;
waitA:
    task->yieldCallback(1);
    goto loopA;
done:
    MsgGroup_Unload(0x35);
    if (unloadCommonBankOnExit != 0) {
        Sound_UnloadCommonBanks(8);
    }
    MenuTransition_Start(0xb, task);
    Shop_RunRecipeMenuExitSequence(task);
    ResourceHeap_Free(4, G);
    gShop = 0;
}
