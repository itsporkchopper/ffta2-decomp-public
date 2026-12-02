#include "ui_transition_preset.h"
#include "item_data.h"
#include "ui_object.h"
#include "ui_list.h"

const UiTransitionPreset gShopRecipeGroupListTransitions = {{
    {12, 0, -144, 0, 0},
    {12, 0, -144, 0, 0},
}};

const UiTransitionPreset gShopRecipeGroupHelpTransitions = {{
    {12, 0, 48, 0, 0},
    {12, 0, 48, 0, 0},
}};


extern void *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitions);
extern void UiObj_ShowTree(void *object);
extern u32 Stub_ReturnZero(void *object, u32 unused);
extern u32 Unit_ResolveSelector(u32 selector);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern s32 Obj_GetStateById(s32 windowId);
extern u32 Obj_GetChoiceIndexById(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);

#pragma push
#pragma opt_lifetimes off
#pragma opt_common_subs off

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(u32 a);
} ShopMainChoiceTaskContext;

extern void ItemMenu_RunBuyList(ShopMainChoiceTaskContext *task);
extern void ItemMenu_RunSellList(ShopMainChoiceTaskContext *task);
extern void Shop_ExitToQueuedSceneScript(ShopMainChoiceTaskContext *task);
extern void Shop_RunRecipeSelectionMenu(ShopMainChoiceTaskContext *task);
extern void Shop_RunSellItemList(ShopMainChoiceTaskContext *task);

/* Shop_RunMainChoiceMenu passes gShopMainChoiceMessageStorage - 2, the
 * window id's address, to Shop_CreateMessageWindow. */
u32 gShopMainMessageWindowId = -1;
u16 gShopMainChoiceMessageStorage[6] = { 0xc353, 0xc354, 0xc355, 0xc356, 0xc357, 0 };
void (*gShopMainChoiceCallbacks[5])(ShopMainChoiceTaskContext *s) = {
    ItemMenu_RunBuyList,
    ItemMenu_RunSellList,
    Shop_ExitToQueuedSceneScript,
    Shop_RunRecipeSelectionMenu,
    Shop_RunSellItemList,
};

extern void EventScript_EnsureChoiceFaceTexture(u32 faceTextureId, u32 flipX);
extern u32 UiResource_AreLoadsComplete(void);
extern u32 ItemMenu_GetEquipmentStateResetFlag(void);
extern void ItemMenu_ClearEquipmentStateResetFlag(void);
extern u32 SaveData_GetFlag(u32 flagIndex);
extern void Shop_CreateMessageWindow(u32 *out, u32 messageId);
extern void Shop_SetMessageWindowText(u32 *p, u32 messageId);
extern void Shop_CreateMainChoiceWindow(u32 *out, u32 arg);

extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void Obj_SetCurrentById(u32 objectId);
extern void Obj_DestroyById(u32 *objectIdInOut);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void Graphics_SetNextScreenFadeSuppressed(u32 mask, u32 suppress);

u32 Shop_RunMainChoiceMenu(ShopMainChoiceTaskContext *task)
{
    u32 choiceWindowId;
    u8 touchYX[2];
    u32 lastShownChoiceIndex;
    u32 choiceIndex;
    u32 touchPressSeen;
    u32 waitFrames;
    u32 pressedKeys;
    u32 touchFlags;

    choiceWindowId = -1;
    choiceIndex = 0;
    touchPressSeen = choiceIndex;
    lastShownChoiceIndex = 5;
    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(Unit_ResolveSelector(0x1a)), 1);
w0:
    if (UiResource_AreLoadsComplete() == 0) {
        task->yieldCallback(1);
        goto w0;
    }
    gShopMainMessageWindowId = -1;
    if (ItemMenu_GetEquipmentStateResetFlag() == 0) {
        if (SaveData_GetFlag(0x4c) == 1) {
            Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), 0xc351);
            waitFrames = 0;
            for (;;) {
                pressedKeys = Pad_GetPressed();
                touchFlags = Touch_GetFlags();
                if (touchFlags & 4) {
                    touchPressSeen = 1;
                }
                if (touchPressSeen != 0 && (touchFlags & 2)) {
                    if (Touch_GetPos(touchYX + 1, touchYX) != 0) {
                        pressedKeys = 1;
                    }
                }
                if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
                    if (pressedKeys & 3) {
                        break;
                    }
                    waitFrames++;
                    if (waitFrames >= 0x78) {
                        break;
                    }
                }
                task->yieldCallback(1);
            }
        }
    } else {
        choiceIndex = 2;
        ItemMenu_ClearEquipmentStateResetFlag();
    }
    Shop_CreateMainChoiceWindow(&choiceWindowId, choiceIndex);
    for (;;) {
        choiceIndex = Obj_GetChoiceIndexById(choiceWindowId);
        if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
            Obj_SetCurrentById(choiceWindowId);
        }
        switch (Obj_GetStateById(choiceWindowId)) {
        case 7:
            if (((u32 *)gShopMainChoiceCallbacks)[choiceIndex] != 0) {
                Obj_RequestCloseById(gShopMainMessageWindowId);
                Obj_RequestCloseById(choiceWindowId);
                while (Obj_GetStateById(gShopMainMessageWindowId) != 6 || Obj_GetStateById(choiceWindowId) != 5) {
                    task->yieldCallback(1);
                }
                gShopMainMessageWindowId = -1;
                Obj_DestroyById(&choiceWindowId);
                task->yieldCallback(1);
                if (choiceIndex == 2) {
                    return 1;
                }
                gShopMainChoiceCallbacks[choiceIndex](task);
                Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[choiceIndex]);
                Shop_CreateMainChoiceWindow(&choiceWindowId, choiceIndex);
            }
            break;
        case 9:
            if (SaveData_GetFlag(0x4c) == 1 && SaveData_GetFlag(0x30) == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                Obj_RequestCloseById(choiceWindowId);
                Shop_SetMessageWindowText((u32 *)(gShopMainChoiceMessageStorage - 2), 0xc352);
            }
            break;
        case 5:
            Obj_DestroyById(&choiceWindowId);
            goto done;
        case 4:
            break;
        default:
            if (lastShownChoiceIndex != choiceIndex) {
                if (Obj_GetStateById(choiceWindowId) == 3) {
                    if (gShopMainMessageWindowId == -1) {
                        Shop_CreateMessageWindow((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[choiceIndex]);
                    } else {
                        Shop_SetMessageWindowText((u32 *)(gShopMainChoiceMessageStorage - 2), gShopMainChoiceMessageStorage[choiceIndex]);
                    }
                    lastShownChoiceIndex = choiceIndex;
                }
            }
            break;
        }
        task->yieldCallback(1);
    }
done:
    touchPressSeen = 0;
    waitFrames = touchPressSeen;
    for (;;) {
        pressedKeys = Pad_GetPressed();
        touchFlags = Touch_GetFlags();
        if (touchFlags & 4) {
            touchPressSeen = 1;
        }
        if (touchPressSeen != 0 && (touchFlags & 2)) {
            if (Touch_GetPos(touchYX + 1, touchYX) != 0) {
                pressedKeys = 1;
            }
        }
        if (Obj_GetStateById(gShopMainMessageWindowId) == 3) {
            if ((pressedKeys & 3) != 0 || ++waitFrames >= 0x78) {
                Obj_RequestCloseById(gShopMainMessageWindowId);
                break;
            }
        }
        task->yieldCallback(1);
    }
    for (;;) {
        if (Obj_GetStateById(gShopMainMessageWindowId) == 6) {
            gShopMainMessageWindowId = -1;
            break;
        }
        task->yieldCallback(1);
    }
    if (SaveData_GetFlag(0x4c) == 1) {
        Graphics_SetNextScreenFadeSuppressed(2, 1);
    }
    return 0;
}
#pragma pop

u32 Shop_GetRecipeSlotIndicatorGroup(u8 *recipeRecord, u32 recipeSlotIndex)
{
    switch (recipeSlotIndex) {
    case 0: return recipeRecord[6];
    case 1: return recipeRecord[0xa];
    case 2: return recipeRecord[0xe];
    case 3: return recipeRecord[0x12];
    case 4: return recipeRecord[0x16];
    case 5: return recipeRecord[0x1a];
    case 6: return recipeRecord[0x1e];
    case 7: return recipeRecord[0x22];
    case 8: return recipeRecord[0x26];
    case 9: return recipeRecord[0x2a];
    }
    return 0;
}

typedef struct { u8 pad[0x84]; u8 refreshPending : 1; } ShopRecipeHelpRefreshView;

void Shop_RequestRecipeGroupHelpRefresh(ShopRecipeHelpRefreshView *window)
{
    window->refreshPending = 1;
}

typedef struct {
    u8 pad[0x84];
    u8 refreshPending : 1;
    u8 pad85[3];
    u32 helpLine0Element;
    u32 helpLine1Element;
    u32 helpLine2Element;
} ShopRecipeHelpTextView;

extern u8 *gShop;
extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 out2);
extern void UiText_SetString(u32 textElement, u32 text, u32 textAux);
extern u32 Text_GetNextSegment(u32 encodedText);

void Shop_UpdateRecipeGroupHelpText(ShopRecipeHelpTextView *window)
{
    u32 remainingText;
    if (window->refreshPending == 0) {
        return;
    }
    window->refreshPending = 0;
    remainingText = Msg_GetString((u16)(*(u16 *)(gShop + gShop[0x1715] * 0x30 + 0x334) + 0xcf08), 0, 0);
    UiText_SetString(window->helpLine0Element, remainingText, 0);
    if (remainingText != 0) {
        remainingText = Text_GetNextSegment(remainingText);
    }
    UiText_SetString(window->helpLine1Element, remainingText, 0);
    if (remainingText != 0) {
        remainingText = Text_GetNextSegment(remainingText);
    }
    UiText_SetString(window->helpLine2Element, remainingText, 0);
}

typedef struct {
    u8 pad[0x24];
    u8 elementStorage[0x64];
    u32 helpLine0Element;
    u32 helpLine1Element;
    u32 helpLine2Element;
} ShopRecipeHelpMessageWindow;


extern u32 ItemMenu_GetSharedLayoutResource(void);

u32 Shop_HandleRecipeGroupHelpMessage(ShopRecipeHelpMessageWindow *window, u32 *message)
{
    UiLayoutHeader *layoutRect;
    UiTransitionPreset transitions;
    u32 sharedLayoutResource;

    switch (*message) {
    case 1:
        sharedLayoutResource = ItemMenu_GetSharedLayoutResource();
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window->elementStorage, sharedLayoutResource, 0xb, window);
        }
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitions = gShopRecipeGroupHelpTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        window->helpLine0Element = (u32)UiElement_FindById(window->elementStorage, 10);
        window->helpLine1Element = (u32)UiElement_FindById(window->elementStorage, 11);
        window->helpLine2Element = (u32)UiElement_FindById(window->elementStorage, 12);
        UiObj_ShowTree(window);
        break;
    case 0xb:
        Shop_UpdateRecipeGroupHelpText((ShopRecipeHelpTextView *)window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#pragma push
#pragma opt_lifetimes off



typedef struct { UiElement *stateElements[5]; } ShopRecipeRowIndicators;

typedef struct {
    u8 pad[0x88];
    UiList *list;
    u32 selectedRowChildrenElement;
    UiElement *groupNameElement;
    UiElement *selectedRowElement;
    UiElement *unselectedRowElement;
    ShopRecipeRowIndicators groupIndicators[5];
} ShopRecipeRowWindow;

extern void UiText_SetMessage(UiElement *o, u32 a, u32 b);
extern void UiElement_SetVisibleWithChildren(u32 element, u32 visible);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

#define G gShop

#pragma opt_strength_reduction off
u32 Shop_DrawRecipeGroupRow(ShopRecipeRowWindow *window, u32 elementStorage, u32 cellContext, u32 rowIndex)
{
    u8 groupStates[8];
    s32 i;
    u32 selectedRowIndex;
    u32 groupIndex;
    u32 z;
    u32 recipeRecord;
    u8 *recipeGroupEntries;
    u8 *recipeGroupEntry;

    recipeGroupEntries = G + 0x334;
    recipeGroupEntry = recipeGroupEntries + rowIndex * 0x30;
    UiText_SetMessage(window->groupNameElement, (u16)(*(u16 *)(recipeGroupEntries + rowIndex * 0x30) + 0x5dc0), 0);
    {u32 t = *(u16 *)(recipeGroupEntries + rowIndex * 0x30); if (t == *(u16 *)(G + 0x18bc)) {
        window->groupNameElement->dimmed = 1;
    } else {
        window->groupNameElement->dimmed = 0;
    }}
    if (window->list == 0) {
        selectedRowIndex = 0;
    } else {
        selectedRowIndex = window->list->columnCount * (window->list->scrollRow + window->list->cursorRow) + (window->list->scrollColumn + window->list->cursorColumn);
    }
    if (rowIndex == selectedRowIndex) {
        window->selectedRowElement->visible = 1;
        window->unselectedRowElement->visible = 0;
        UiElement_SetVisibleWithChildren(window->selectedRowChildrenElement, 1);
    } else {
        window->selectedRowElement->visible = 0;
        window->unselectedRowElement->visible = 1;
        UiElement_SetVisibleWithChildren(window->selectedRowChildrenElement, 0);
    }
    recipeRecord = *(u32 *)(recipeGroupEntry + 4);
    MI_CpuFill8(groupStates, 1, 5);
    z = i = 0;
    goto cond1;
body1:
    {
        switch (*(u32 *)(G + rowIndex * 0x30 + i * 4 + 0x33c)) {
        case 0:
            break;
        case 1:
            groupIndex = Shop_GetRecipeSlotIndicatorGroup((u8 *)recipeRecord, (u8)i) - 1;
            if (groupStates[groupIndex] == 1 || !groupStates[groupIndex]) {
                groupStates[groupIndex] = 2;
            }
            break;
        case 2:
            groupIndex = Shop_GetRecipeSlotIndicatorGroup((u8 *)recipeRecord, (u8)i) - 1;
            groupStates[groupIndex] = 3;
            break;
        case 3:
            groupIndex = Shop_GetRecipeSlotIndicatorGroup((u8 *)recipeRecord, (u8)i) - 1;
            if (groupStates[groupIndex] == 1) {
                groupStates[groupIndex] = z;
            }
            break;
        }
    }
    i++;
cond1:
    if (i < 10) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        ShopRecipeRowIndicators *indicators = &window->groupIndicators[i];
        switch (groupStates[i]) {
        case 0:
            indicators->stateElements[0]->visible = 1; indicators->stateElements[1]->visible = 0; indicators->stateElements[2]->visible = 0; indicators->stateElements[3]->visible = 0; indicators->stateElements[4]->visible = 0;
            break;
        case 1:
            indicators->stateElements[0]->visible = 0; indicators->stateElements[1]->visible = 1; indicators->stateElements[2]->visible = 0; indicators->stateElements[3]->visible = 0; indicators->stateElements[4]->visible = 0;
            break;
        case 2:
            indicators->stateElements[0]->visible = 0; indicators->stateElements[1]->visible = 0; indicators->stateElements[2]->visible = 1; indicators->stateElements[3]->visible = 0; indicators->stateElements[4]->visible = 0;
            break;
        case 3:
            indicators->stateElements[0]->visible = 0; indicators->stateElements[1]->visible = 0; indicators->stateElements[2]->visible = 0; indicators->stateElements[3]->visible = 1; indicators->stateElements[4]->visible = 0;
            break;
        case 4:
            indicators->stateElements[0]->visible = 0; indicators->stateElements[1]->visible = 0; indicators->stateElements[2]->visible = 0; indicators->stateElements[3]->visible = 0; indicators->stateElements[4]->visible = 1;
            break;
        }
    }
    i++;
cond2:
    if (i < 5) goto body2;
    return 1;
}
#pragma opt_strength_reduction reset

#undef G
#pragma pop


typedef struct {
    UiObj base;
    u8 unk_7c[0x4];
    u32 helpWindow;
    u32 pad84;
    UiList *list;
    u32 rowElements[0x1d];
    u8 hitRects[4];
} ShopRecipeGroupWindowAccess;



extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 textBufferSlotBlockCount);
extern void UiObj_SetHitTestEnabled(UiList *x, u32 enabled);
extern void UiList_SetItemDrawCallback(UiList *x, void *drawCallback);
extern void UiList_InitHitRects(UiList *x, void *hitRects, u32 elementId, u32 skipHitRectPopulation);



extern void UiList_HandleInput(UiList *x, u32 keyMask, u32 navigationKeys, u32 c, u32 touchInputBits);
extern void Shop_SetPreviewRecipeGroup(u32 recipeGroupId);
extern void UiTextPanel_SetGroupOffset(u32 i, u32 b, u32 c);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void UiTextPanel_SetNormalBrightnessById(u32 panelId, u32 normalBrightnessEnabled);
extern void HitRects_Register(void *a);
extern void HitRects_Unregister(void *a);
extern void UiTextPanel_HideById(u32 panelId);

#define G gShop

u32 Shop_HandleRecipeGroupListMessage(ShopRecipeGroupWindowAccess *window, u32 *message)
{
    UiLayoutHeader *layoutRecord;
    UiTransitionPreset transitions;
    u32 layoutHandle;
    u8 *contentWindow;
    u32 listItemIndex;

    switch (message[0]) {
    case 1:
        if (window != 0) {
            UiElements_SetTextBufferSlotBlockCount(&window->base.elementStorage, 0x1e);
        }
        layoutHandle = ItemMenu_GetSharedLayoutResource();
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&window->base.elementStorage, layoutHandle, 9, window);
        }
        UiObj_SetRect(window, layoutRecord->originX, layoutRecord->originY, layoutRecord->width, layoutRecord->height);
        window->list = (UiList *)((UiChildListElement *)UiElement_FindById(&window->base.elementStorage, 10))->childList;
        if (window->list != 0) {
            window->list->actionSoundsSuppressed = 1;
        }
        UiObj_SetHitTestEnabled(window->list, 0);
        if (window->list != 0) {
            contentWindow = (u8 *)window->list->renderObject;
        } else {
            contentWindow = 0;
        }
        window->rowElements[0] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0);
        window->rowElements[1] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 4);
        window->rowElements[2] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 7);
        window->rowElements[3] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 6);
        window->rowElements[4] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0xb);
        window->rowElements[5] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0xc);
        window->rowElements[6] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0xd);
        window->rowElements[7] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0xe);
        window->rowElements[8] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0xf);
        window->rowElements[9] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x11);
        window->rowElements[10] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x12);
        window->rowElements[11] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x13);
        window->rowElements[12] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x14);
        window->rowElements[13] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x15);
        window->rowElements[14] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x17);
        window->rowElements[15] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x18);
        window->rowElements[16] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x19);
        window->rowElements[17] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x1a);
        window->rowElements[18] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x1b);
        window->rowElements[19] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x1d);
        window->rowElements[20] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x1e);
        window->rowElements[21] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x1f);
        window->rowElements[22] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x20);
        window->rowElements[23] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x21);
        window->rowElements[24] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x23);
        window->rowElements[25] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x24);
        window->rowElements[26] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x25);
        window->rowElements[27] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x26);
        window->rowElements[28] = (u32)UiElement_FindById(&((UiObj *)contentWindow)->elementStorage, 0x27);
        UiList_SetItemDrawCallback(window->list, Shop_DrawRecipeGroupRow);
        UiList_InitHitRects(window->list, window->hitRects, 0xffff, 0);
        if (window->list != 0) {
            window->list->cancelTextPanelId = 0x4a;
        }
        transitions = gShopRecipeGroupListTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        Sound_PlayMenuEffect(0xc);
        break;
    case 12:
        G[0x1717] = 0;
        {
            UiList *list = window->list;
            u32 pressedKeys = Pad_GetPressed();
            u32 repeatKeys = Pad_GetRepeat();
            u32 heldKeys = Pad_GetHeld();
            UiList_HandleInput(list, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        }
        break;
    case 13:
        switch (message[1]) {
        case 0x8000:
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * (window->list->scrollRow + window->list->cursorRow) + (window->list->scrollColumn + window->list->cursorColumn);
            }
            G[0x1715] = listItemIndex;
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * window->list->scrollRow + (window->list->scrollColumn + window->list->cursorColumn);
            }
            G[0x1716] = listItemIndex;
            *(u16 *)(G + 0x1718) = *(u16 *)(G + G[0x1715] * 0x30 + 0x334);
            Shop_RequestRecipeGroupHelpRefresh((ShopRecipeHelpRefreshView *)window->helpWindow);
            Shop_SetPreviewRecipeGroup(*(u16 *)(G + 0x1718));
            Sound_PlayMenuEffect(8);
            break;
        case 0x8001:
            if (window->list == 0) {
                listItemIndex = 0;
            } else {
                listItemIndex = window->list->columnCount * (window->list->scrollRow + window->list->cursorRow) + (window->list->scrollColumn + window->list->cursorColumn);
            }
            if (*(u16 *)(G + 0x18bc) == *(u16 *)(G + (u8)listItemIndex * 0x30 + 0x334)) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(1);
                *(u32 *)G = 1;
            }
            break;
        case 0x8002:
            if (SaveData_GetFlag(0x30) != 0 || G[0x18b2] != 0) {
                G[0x1717] = 1;
                Sound_PlayMenuEffect(4);
            } else {
                Sound_PlayMenuEffect(0xa);
            }
            break;
        }
        break;
    case 3:
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x4a, 0x23de, 0);
        break;
    case 8:
        if (SaveData_GetFlag(0x30) == 0 && G[0x18b2] == 0) {
            UiTextPanel_SetNormalBrightnessById(0x4a, 0);
        } else {
            UiTextPanel_SetNormalBrightnessById(0x4a, 1);
        }
        break;
    case 5:
        HitRects_Register(window->hitRects);
        break;
    case 4:
        HitRects_Unregister(window->hitRects);
        UiTextPanel_HideById(0x4a);
        break;
    case 6:
        *(u16 *)(G + 0x18bc) = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#undef G

typedef struct { u8 pad[0x2b]; u8 sortKey; } ShopRecipeGroupSortKeyView;
typedef struct { u32 a; ShopRecipeGroupSortKeyView *recipeGroup; } ShopRecipeGroupSortEntry;

s32 Shop_CompareRecipeGroupsForDisplay(ShopRecipeGroupSortEntry *entryA, ShopRecipeGroupSortEntry *entryB)
{
    return entryA->recipeGroup->sortKey - entryB->recipeGroup->sortKey;
}
