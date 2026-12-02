#include "pad.h"
#include "ui_object.h"
#include "ui_list.h"
#pragma opt_lifetimes off
typedef struct ItemMenuRefreshAccess { u8 pad[0x84]; u8 refreshRequested : 1; } ItemMenuRefreshAccess;
typedef struct { u8 pad[8]; u32 f8; } Bu;
typedef struct { u16 a, b; } UiTransitionHalfwordPair;
typedef struct { UiTransitionHalfwordPair pairs[4]; } UiTransitionConfigCopy;
typedef struct {
    u8 pad0[0x7c];
    ItemMenuRefreshAccess *categoryPanel;
    ItemMenuRefreshAccess *helpPanel;
    u8 panelEventBits;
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
    void *stockMarkElement;
    void *ownedQuantityElement;
    void *equippedQuantityElement;
    void *priceElement;
    UiElement *itemNameElement;
    UiElement *f1f4;
    UiElement *f1f8;
    UiElement *equipmentRowIndicatorElement;
    UiElement *depthCaptureElement;
    void *f204;
    void *f208;
    void *iconElement;
} ItemMenuListPanelAccess;
typedef struct {
    u32 interactionState;
    u32 menuMode;
    u16 itemIds[0x500];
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
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, s32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern UiChildListElement *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiList_SetItemDrawCallback(void *listWidget, void *itemDrawCallback);
extern void UiList_InitHitRects(void *listWidget, void *hitRects, s32 elementId, s32 skipInitialPopulation);
extern u32 UiList_GetVisibleRowCount(void *listWidget);
extern void *Mem_AllocByCategory(u32 byteCount, s32 allocationCategory);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void *ItemIcon_CreateTextureStrip(void *textureNameKey, s32 rowCount, s32 textureFlags);
extern void UiImage_SetTexture(void *imageElement, void *textureResource);
extern void UiObj_ConfigureTransitions(void *object, UiTransitionHalfwordPair *transitionDescriptors);
extern void UiObj_ShowTree(void *object);
extern void Sound_PlayMenuEffect(s32 menuEffectId);
extern void HitRects_Register(void *hitRects);
extern void HitRects_Unregister(void *hitRects);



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
        UiLayoutHeader *layout;
        void *listWidget;
        UiTransitionConfigCopy transitions;
        u32 layoutResource = gItemMenuControlStateStorage.layoutResource;
        if (panel == 0) {
            layout = 0;
        } else {
            layout = UiElements_BuildFromLayout(&((UiObj *)panel)->elementStorage, layoutResource, 3, panel);
        }
        UiObj_SetRect(panel, layout->originX, layout->originY, layout->width, layout->height);
        listWidget = UiElement_FindById(&((UiObj *)panel)->elementStorage, 0x3f)->childList;
        panel->listWidget = listWidget;
        if (listWidget != 0) {
            ((UiList *)listWidget)->actionSoundsSuppressed = 1;
        }
        UiList_SetItemDrawCallback(panel->listWidget, ItemMenu_DrawItemRow);
        UiList_InitHitRects(panel->listWidget, ((u8 *)panel + 0x90), 0xffff, 0);
        {
            UiObj *renderObject = panel->listWidget ? ((UiList *)panel->listWidget)->renderObject : 0;
            panel->selectionMarker = UiElement_FindById(&renderObject->elementStorage, 0);
            panel->depthCaptureElement = (UiElement *)UiElement_FindById(&renderObject->elementStorage, 0x18);
            panel->stockMarkElement = UiElement_FindById(&renderObject->elementStorage, 0x16);
            panel->ownedQuantityElement = UiElement_FindById(&renderObject->elementStorage, 4);
            panel->equippedQuantityElement = UiElement_FindById(&renderObject->elementStorage, 7);
            panel->priceElement = UiElement_FindById(&renderObject->elementStorage, 0xa);
            panel->f204 = UiElement_FindById(&renderObject->elementStorage, 0x22);
            panel->f208 = UiElement_FindById(&renderObject->elementStorage, 0x25);
            panel->itemNameElement = (UiElement *)UiElement_FindById(&renderObject->elementStorage, 0x13);
            panel->f1f4 = (UiElement *)UiElement_FindById(&renderObject->elementStorage, 0x12);
            panel->f1f8 = (UiElement *)UiElement_FindById(&renderObject->elementStorage, 0x11);
            panel->equipmentRowIndicatorElement = (UiElement *)UiElement_FindById(&renderObject->elementStorage, 0x2d);
            panel->iconElement = UiElement_FindById(&renderObject->elementStorage, 0x15);
        }
        panel->f1f4->visible = 0;
        panel->f1f8->visible = 0;
        panel->depthCaptureElement->drawDepthCaptureEnabled = 1;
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
        panel->panelEventBits &= ~2;
        UiObj_ShowTree(panel);
        Sound_PlayMenuEffect(0xc);
        break;
    }
    case 5:
        HitRects_Register(((u8 *)panel + 0x90));
        panel->panelEventBits |= 2;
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
        UiList *listWidget;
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
            UiList *listWidget = panel->listWidget;
            s32 selectedIndex;
            if (listWidget == 0) {
                selectedIndex = 0;
            } else {
                selectedIndex = listWidget->scrollColumn + listWidget->cursorColumn + listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow);
            }
            gItemMenuControlStateStorage.listState->selectedIndex = selectedIndex;
            gItemMenuControlStateStorage.listState->selectedItem = &gItemMenuControlStateStorage.listState->itemIds[gItemMenuControlStateStorage.listState->selectedIndex];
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
        panel->panelEventBits &= ~2;
        panel->panelEventBits &= ~4;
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
        panel->panelEventBits |= 4;
        break;
    default:
        return Stub_ReturnZero(panel, 0);
    }
    return 0;
}

const UiTransitionHalfwordPair gItemMenuItemListTransitionStorage[4] = { { 10, 0 }, { 192, 0 }, { 15, 0 }, { 192, 0 } };
