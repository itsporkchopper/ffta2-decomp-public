#include "types.h"

typedef struct { u16 h[8]; } ShopSellListTransitionConfig;
typedef struct { u8 pad[8]; u32 lo : 31; u32 hi : 1; } ShopSellElementFlagAccess;
typedef struct { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } ShopSellLayoutRectAccess;
typedef struct {
    u8 pad[0x14];
    u8 *f14;
} R;
typedef struct {
    u8 pad[0x24];
    u8 sub24[0x58];
    u8 pad7c[4];
    u32 f80;
    u32 pad84;
    u8 *list;
    u8 visibleRowCount;
    u8 pad8d[3];
    u32 *rowIconBuffers;
    u32 rowIconTexture;
    u32 selectionMarker;
    u32 h9c;
    u32 ha0;
    u32 ownedCountElement;
    u32 sellPriceElement;
    u32 itemTextElement;
    u32 iconImage;
    u32 hb4;
    u32 hb8;
    u32 hbc;
    u32 hc0;
    ShopSellElementFlagAccess *wc4;
    u32 hc8;
    u32 hcc;
    u8 subd0[1];
} ShopSellListWindowAccess;
typedef struct {
    u8 pad[0x19c];
    u8 f19c;
    u8 selectedItemIndex;
    u8 selectionCacheIndex;
    u8 pad1;
    u8 selectedIndexCache[8];
    u8 viewStartIndexCache[8];
    u8 pad2[0x1d2 - 0x1b0];
    u8 secondaryActionRequested;
    u8 primaryActionRequested;
} ShopSellRuntimeAccess;
typedef struct { u32 a; ShopSellRuntimeAccess *sellRuntime; } ShopSellGlobalAccess;

extern ShopSellGlobalAccess gShop;
extern ShopSellListTransitionConfig gShopSellItemListTransitions;
extern u8 gItemIconTextureNameStorage[];

extern u32 ItemMenu_GetSharedLayoutResource(void);
extern ShopSellLayoutRectAccess *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(void *, void *);
extern u32 UiList_GetVisibleRowCount(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 ItemIcon_CreateTextureStrip(void *, u32, u32);
extern void UiImage_SetTexture(u32, u32);
extern void UiList_InitHitRects(void *, void *, u32, u32);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void UiObj_ShowTree(void *);
extern void Sound_PlayMenuEffect(u32);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *, u32, u32, u32, u32);
extern void Shop_RequestSellItemHelpRefresh(u32);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_Show(u32, u32, u32, u32);
extern void UiTextPanel_SetPaletteFlashEnabledById(u32, u32);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void UiTextPanel_HideById(u32);
extern void Mem_FreeAny(void *);
extern void UiTexture_Release(u32);
extern s32 Stub_ReturnZero(void *, u32);
extern s32 Shop_DrawSellItemRow(void);

typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pad1[2];
    s16 sa2;
    s16 sa4;
    s16 sa6;
    s16 sa8;
} ShopSellListSelectionAccess;

#pragma opt_lifetimes off
s32 Shop_HandleSellItemListMessage(ShopSellListWindowAccess *window, u32 *message)
{
    s32 rowIndex;
    switch (message[0]) {
    case 1: {
        ShopSellLayoutRectAccess *layoutRecord;
        u8 *listElement;
        u8 *list;
        u8 *rowWindow;
        u32 k;
        ShopSellListTransitionConfig transitions;
        u32 layoutHandle = ItemMenu_GetSharedLayoutResource();
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(window->sub24, layoutHandle, 0xd, window);
        }
        UiObj_SetRect(window, layoutRecord->x, layoutRecord->y, layoutRecord->width, layoutRecord->height);
        listElement = UiElement_FindById(window->sub24, 0x2b);
        window->list = *(u8 **)(listElement + 0x14);
        if (window->list != 0) {
            *(u32 *)(window->list + 0xc4) |= 0x40;
        }
        UiList_SetItemDrawCallback(window->list, Shop_DrawSellItemRow);
        list = window->list;
        if (list != 0) {
            rowWindow = *(u8 **)(list + 0x7c);
        } else {
            rowWindow = 0;
        }
        window->selectionMarker = (u32)UiElement_FindById(rowWindow + 0x24, 0);
        window->h9c = (u32)UiElement_FindById(rowWindow + 0x24, 0xe);
        window->ha0 = (u32)UiElement_FindById(rowWindow + 0x24, 0xd);
        window->ownedCountElement = (u32)UiElement_FindById(rowWindow + 0x24, 5);
        window->sellPriceElement = (u32)UiElement_FindById(rowWindow + 0x24, 0x11);
        window->itemTextElement = (u32)UiElement_FindById(rowWindow + 0x24, 4);
        window->iconImage = (u32)UiElement_FindById(rowWindow + 0x24, 0x10);
        window->hb4 = (u32)UiElement_FindById(rowWindow + 0x24, 9);
        window->hb8 = (u32)UiElement_FindById(rowWindow + 0x24, 0xa);
        window->hbc = (u32)UiElement_FindById(rowWindow + 0x24, 0xb);
        window->hc0 = (u32)UiElement_FindById(rowWindow + 0x24, 0x2c);
        window->wc4 = (ShopSellElementFlagAccess *)UiElement_FindById(rowWindow + 0x24, 0x17);
        window->hc8 = (u32)UiElement_FindById(rowWindow + 0x24, 0x21);
        window->hcc = (u32)UiElement_FindById(rowWindow + 0x24, 0x24);
        window->wc4->hi = 1;
        window->visibleRowCount = UiList_GetVisibleRowCount(window->list);
        window->rowIconBuffers = Mem_AllocByCategory(window->visibleRowCount * 4, 0);
        rowIndex = 0;
        goto c1;
    b1:
        window->rowIconBuffers[rowIndex] = (u32)Mem_AllocByCategory(0x80, 0);
        MI_CpuFill8((void *)window->rowIconBuffers[rowIndex], 0, 0x80);
        rowIndex++;
    c1:
        if (rowIndex < window->visibleRowCount) goto b1;
        window->rowIconTexture = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, window->visibleRowCount, 3);
        UiImage_SetTexture(window->iconImage, window->rowIconTexture);
        UiList_InitHitRects(window->list, window->subd0, 0xffff, 0);
        if (window->list != 0) {
            *(u8 *)(window->list + 0xbf) = 0x4a;
        }
        transitions = gShopSellItemListTransitions;
        UiObj_ConfigureTransitions(window, &transitions);
        UiObj_ShowTree(window);
        Sound_PlayMenuEffect(0xc);
        break;
    }
    case 12: {
        u8 *list;
        u32 pressedKeys, repeatKeys, heldKeys;
        gShop.sellRuntime->secondaryActionRequested = 0;
        gShop.sellRuntime->primaryActionRequested = 0;
        list = window->list;
        pressedKeys = Pad_GetPressed();
        repeatKeys = Pad_GetRepeat();
        heldKeys = Pad_GetHeld();
        UiList_HandleInput(list, pressedKeys, repeatKeys, heldKeys, Touch_GetFlags());
        break;
    }
    case 8: {
        ShopSellListSelectionAccess *listSelection;
        s32 viewStartIndex;
        ShopSellRuntimeAccess *sellRuntime = gShop.sellRuntime;
        sellRuntime->selectedIndexCache[sellRuntime->selectionCacheIndex] = sellRuntime->selectedItemIndex;
        listSelection = (ShopSellListSelectionAccess *)window->list;
        if (listSelection == 0) {
            viewStartIndex = 0;
        } else {
            viewStartIndex = listSelection->columnCount * listSelection->sa6 + (listSelection->sa8 + listSelection->sa2);
        }
        gShop.sellRuntime->viewStartIndexCache[gShop.sellRuntime->selectionCacheIndex] = viewStartIndex;
        break;
    }
    case 13:
        switch (message[1]) {
        case 0x8000: {
            ShopSellListSelectionAccess *listSelection = (ShopSellListSelectionAccess *)window->list;
            s32 selectedItemIndex;
            if (listSelection == 0) {
                selectedItemIndex = 0;
            } else {
                selectedItemIndex = listSelection->columnCount * (listSelection->sa6 + listSelection->sa4) + (listSelection->sa8 + listSelection->sa2);
            }
            gShop.sellRuntime->selectedItemIndex = selectedItemIndex;
            Shop_RequestSellItemHelpRefresh(window->f80);
            Sound_PlayMenuEffect(8);
            break;
        }
        case 0x8001:
            gShop.sellRuntime->primaryActionRequested = 1;
            break;
        case 0x8002:
            gShop.sellRuntime->secondaryActionRequested = 1;
            break;
        }
        break;
    case 3:
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(1, 0x4a, 0x23de, 0);
        UiTextPanel_SetPaletteFlashEnabledById(0x4a, 0);
        break;
    case 5:
        HitRects_Register(window->subd0);
        break;
    case 4:
        HitRects_Unregister(window->subd0);
        UiTextPanel_HideById(0x4a);
        break;
    case 2: {
        rowIndex = 0;
        goto c2;
    b2:
        Mem_FreeAny((void *)window->rowIconBuffers[rowIndex]);
        rowIndex++;
    c2:
        if (rowIndex < window->visibleRowCount) goto b2;
        Mem_FreeAny(window->rowIconBuffers);
        window->rowIconBuffers = 0;
        UiTexture_Release(window->rowIconTexture);
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#pragma opt_lifetimes reset
