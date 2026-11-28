#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 pad : 22; u32 enabled : 1; u32 mid : 8; u32 b31 : 1; } UiElementHeaderBitsAccess;
typedef struct { u8 pad[8]; UiElementHeaderBitsAccess flagsAndWeights; } UiElementHeaderAccess;
typedef struct { u8 pad[0x7c]; void *child; u8 pad80[0x44]; u32 fc4; } UiListChildAccess;
typedef struct { u8 pad[0x9e]; s16 columnCount; s16 itemCount; s16 cursorColumn; s16 cursorRow; s16 scrollRow; s16 scrollColumn; } UiListIndexAccess;
typedef struct ItemMenuRefreshAccess { u8 pad[0x84]; u8 refreshRequested : 1; } ItemMenuRefreshAccess;
typedef struct { u8 pad[8]; u32 f8; } Bu;
typedef struct { u8 pad[0x14]; void *listWidget; } UiListElementAccess;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } UiLayoutBoundsAccess;
typedef struct { u16 a, b; } UiTransitionHalfwordPair;
typedef struct { UiTransitionHalfwordPair pairs[4]; } UiTransitionConfigCopy;
typedef struct {
    u8 pad0[0x7c];
    ItemMenuRefreshAccess *categoryPanel;
    ItemMenuRefreshAccess *helpPanel;
    u8 b84;
    u8 pad85[3];
    void *listWidget;
    u8 pad8c;
    u8 visibleRowCount;
    u8 confirmPending;
    u8 pad8f;
    u8 hitRects[0x144];
    void **iconTextures;
    void *rowTextureResource;
    void *selectionMarker;
    void *f1e0;
    void *ownedQuantityElement;
    void *equippedQuantityElement;
    void *priceElement;
    UiElementHeaderAccess *itemNameElement;
    UiElementHeaderAccess *f1f4;
    UiElementHeaderAccess *f1f8;
    UiElementHeaderAccess *equipmentRowIndicatorElement;
    UiElementHeaderAccess *f200;
    void *f204;
    void *f208;
    void *iconElement;
} ItemMenuListPanelAccess;
typedef struct {
    u32 interactionState;
    u32 menuMode;
    u16 h8[0x500];
    u8 itemCount;
    u8 selectedIndex;
    u8 pada[2];
    u16 *selectedItem;
    s32 categoryIndex;
    u8 savedSelection[8];
    u8 savedScroll[8];
} ItemMenuListStateAccess;
extern struct { u32 f0; u32 layoutResource; ItemMenuListStateAccess *listState; } gItemMenuControlStateStorage;
extern const UiTransitionHalfwordPair gItemMenuItemListTransitionStorage[4];
extern u8 gItemIconTextureNameStorage[];
extern UiLayoutBoundsAccess *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern UiListElementAccess *UiElement_FindById(void *elementStorage, s32 id);
extern void UiList_SetItemDrawCallback(void *listWidget, void *itemDrawCallback);
extern void UiList_InitHitRects(void *listWidget, void *hitRects, s32 elementId, s32 skipInitialPopulation);
extern u32 UiList_GetVisibleRowCount(void *listWidget);
extern void *Mem_AllocByCategory(u32 byteCount, s32 allocationCategory);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void *ItemIcon_CreateTextureStrip(void *textureNameKey, s32 rowCount, s32 c);
extern void UiImage_SetTexture(void *imageElement, void *textureResource);
extern void UiObj_ConfigureTransitions(void *object, UiTransitionHalfwordPair *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern void Sound_PlayMenuEffect(s32 menuEffectId);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *listWidget, s32 pressedKeys, s32 repeatKeys, s32 heldKeys, s32 touchFlags);
extern void ItemInfo_SetItem(u32 itemId);
extern void Mem_FreeAny(void *allocation);
extern void UiTexture_Release(void *textureResource);
extern s32 Stub_ReturnZero(void *o, s32 a);
extern void ItemMenu_DrawItemRow(void);

s32 ItemMenu_HandleItemListEvent(ItemMenuListPanelAccess *panel, s32 *message)
{
    s32 visibleRowIndex;
    switch (message[0]) {
    case 1: {
        UiLayoutBoundsAccess *layout;
        void *listWidget;
        UiTransitionConfigCopy transitions;
        u32 layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (panel == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout((u8 *)panel + 0x24, layoutResource, 3, panel);
        }
        UiObj_SetRect(panel, layout->x, layout->y, layout->width, layout->height);
        listWidget = UiElement_FindById((u8 *)panel + 0x24, 0x3f)->listWidget;
        panel->listWidget = listWidget;
        if (listWidget != 0) {
            ((UiListChildAccess *)listWidget)->fc4 |= 0x40;
        }
        UiList_SetItemDrawCallback(panel->listWidget, ItemMenu_DrawItemRow);
        UiList_InitHitRects(panel->listWidget, ((u8 *)panel + 0x90), 0xffff, 0);
        {
            void *child = panel->listWidget ? ((UiListChildAccess *)panel->listWidget)->child : 0;
            panel->selectionMarker = UiElement_FindById((u8 *)child + 0x24, 0);
            panel->f200 = (UiElementHeaderAccess *)UiElement_FindById((u8 *)child + 0x24, 0x18);
            panel->f1e0 = UiElement_FindById((u8 *)child + 0x24, 0x16);
            panel->ownedQuantityElement = UiElement_FindById((u8 *)child + 0x24, 4);
            panel->equippedQuantityElement = UiElement_FindById((u8 *)child + 0x24, 7);
            panel->priceElement = UiElement_FindById((u8 *)child + 0x24, 0xa);
            panel->f204 = UiElement_FindById((u8 *)child + 0x24, 0x22);
            panel->f208 = UiElement_FindById((u8 *)child + 0x24, 0x25);
            panel->itemNameElement = (UiElementHeaderAccess *)UiElement_FindById((u8 *)child + 0x24, 0x13);
            panel->f1f4 = (UiElementHeaderAccess *)UiElement_FindById((u8 *)child + 0x24, 0x12);
            panel->f1f8 = (UiElementHeaderAccess *)UiElement_FindById((u8 *)child + 0x24, 0x11);
            panel->equipmentRowIndicatorElement = (UiElementHeaderAccess *)UiElement_FindById((u8 *)child + 0x24, 0x2d);
            panel->iconElement = UiElement_FindById((u8 *)child + 0x24, 0x15);
        }
        panel->f1f4->flagsAndWeights.enabled = 0;
        panel->f1f8->flagsAndWeights.enabled = 0;
        panel->f200->flagsAndWeights.b31 = 1;
        panel->visibleRowCount = UiList_GetVisibleRowCount(panel->listWidget);
        panel->iconTextures = Mem_AllocByCategory(panel->visibleRowCount << 2, 0);
        visibleRowIndex = 0;
        goto lc1;
        lb1:
        panel->iconTextures[visibleRowIndex] = Mem_AllocByCategory(0x80, 0);
        MI_CpuFill8(panel->iconTextures[visibleRowIndex], 0, 0x80);
        visibleRowIndex++;
        lc1:
        if (visibleRowIndex < panel->visibleRowCount) goto lb1;
        panel->rowTextureResource = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, panel->visibleRowCount, 3);
        UiImage_SetTexture(panel->iconElement, panel->rowTextureResource);
        transitions = *(UiTransitionConfigCopy *)gItemMenuItemListTransitionStorage;
        UiObj_ConfigureTransitions(panel, transitions.pairs);
        panel->b84 &= ~2;
        UiObj_ShowTree(panel);
        Sound_PlayMenuEffect(0xc);
        break;
    }
    case 5:
        HitRects_Register(((u8 *)panel + 0x90));
        panel->b84 |= 2;
        break;
    case 12: {
        void *listWidget;
        s32 pressedKeys, repeatKeys, heldKeys;
        panel->confirmPending = 0;
        listWidget = panel->listWidget;
        pressedKeys = Pad_GetPressed();
        repeatKeys = Pad_GetRepeat();
        heldKeys = Pad_GetHeld();
        UiList_HandleInput(listWidget, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        break;
    }
    case 8: {
        UiListIndexAccess *listWidget;
        s32 firstVisibleIndex;
        gItemMenuControlStateStorage.listState->savedSelection[gItemMenuControlStateStorage.listState->categoryIndex] = gItemMenuControlStateStorage.listState->selectedIndex;
        listWidget = panel->listWidget;
        if (listWidget == 0) {
            firstVisibleIndex = 0;
        } else {
            firstVisibleIndex = listWidget->scrollColumn + listWidget->cursorColumn + listWidget->columnCount * listWidget->scrollRow;
        }
        gItemMenuControlStateStorage.listState->savedScroll[gItemMenuControlStateStorage.listState->categoryIndex] = firstVisibleIndex;
        break;
    }
    case 13:
        switch (message[1]) {
        case 0x8000: {
            UiListIndexAccess *listWidget = panel->listWidget;
            s32 selectedIndex;
            if (listWidget == 0) {
                selectedIndex = 0;
            } else {
                selectedIndex = listWidget->scrollColumn + listWidget->cursorColumn + listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow);
            }
            gItemMenuControlStateStorage.listState->selectedIndex = selectedIndex;
            gItemMenuControlStateStorage.listState->selectedItem = &gItemMenuControlStateStorage.listState->h8[gItemMenuControlStateStorage.listState->selectedIndex];
            if (gItemMenuControlStateStorage.listState->menuMode != 2) {
                ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
            }
            Sound_PlayMenuEffect(8);
            ((ItemMenuRefreshAccess *)panel)->refreshRequested = 1;
            panel->categoryPanel->refreshRequested = 1;
            panel->helpPanel->refreshRequested = 1;
            break;
        }
        case 0x8001:
            panel->confirmPending = 1;
            break;
        case 0x8002:
            break;
        }
        break;
    case 4:
        HitRects_Unregister(((u8 *)panel + 0x90));
        panel->b84 &= ~2;
        panel->b84 &= ~4;
        break;
    case 2: {
        visibleRowIndex = 0;
        goto lc2;
        lb2:
        Mem_FreeAny(panel->iconTextures[visibleRowIndex]);
        visibleRowIndex++;
        lc2:
        if (visibleRowIndex < panel->visibleRowCount) goto lb2;
        Mem_FreeAny(panel->iconTextures);
        panel->iconTextures = 0;
        UiTexture_Release(panel->rowTextureResource);
        break;
    }
    case 6:
        panel->b84 |= 4;
        break;
    default:
        return Stub_ReturnZero(panel, 0);
    }
    return 0;
}
