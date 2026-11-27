#include "types.h"
typedef struct { u32 pad : 27; u32 b27 : 1; u32 rest : 4; } F8;
typedef struct { u32 pad : 22; u32 b22 : 1; u32 rest : 9; } F9;
typedef struct { u32 f0; u32 f4; F8 *dummy; } X;
typedef struct { u8 pad[8]; F8 f8; } B;
typedef struct { u8 pad[8]; F9 f8; } C;
typedef struct { u8 pad[0x9e]; s16 f9e; s16 fa0; s16 fa2; s16 fa4; s16 fa6; s16 fa8; } W;
typedef struct {
    u8 pad0[0x84];
    u8 f84 : 1;
    u8 pad85[3];
    W *listWidget;
    u8 pad8c[0x148];
    s32 *iconTextures;
    u8 pad1d8[4];
    void *selectionMarker;
    void *f1e0;
    void *ownedQuantityElement;
    void *equippedQuantityElement;
    void *priceElement;
    B *itemNameElement;
    u8 pad1f4[8];
    C *f1fc;
    void *f200;
    u8 pad204[8];
    void *iconElement;
} O;
typedef struct {
    u32 f0;
    u32 mode;
    u16 itemStorage[0x500];
    u8 itemCount;
    u8 ba09;
    u8 pada[2];
    u16 *fa0c;
    s32 categoryIndex;
} Q;
typedef struct { u8 pad[0x24]; u8 lo : 5; u8 f5 : 1; u8 rest : 2; } E;
extern struct { u32 f0; u32 f4_unused; Q *listState; } gItemMenuControlStateStorage;
extern void UiElement_SetVisibleWithChildren(void *o, s32 f);
extern void UiNumber_SetValue(void *o, s32 a, s32 b);
extern void UiText_SetMessage(void *o, u32 a, s32 b);
extern u32 Inventory_GetEquippedCount(u32 id);
extern u32 Inventory_GetOwnedCount(u32 id);
extern s32 ItemMenu_GetBuyPrice(u32 id);
extern s32 ItemMenu_GetSellPrice(u32 id);
extern s32 ItemMenu_CheckPurchase(u32 id, s32 a, u32 b);
extern s32 ItemMenu_CheckSale(u32 id, u32 a, u32 b);
extern void UiImage_QueueTextureUpload(void *o, s32 a, s32 b, s32 c);
extern u32 UiList_GetVisibleRowCount(W *w);
extern void *ItemIcon_CopyTextureAndGetPaletteIndex(s32 a, u32 id);
extern void UiImage_SetPaletteIndex(void *o, void *p);
extern E *ItemData_GetRecord(u32 id);
extern s32 ItemMenu_GetEquipmentRowIndicatorFlag(u32 id);

typedef struct { u8 itemFlags[256]; } Row;
static inline s32 inr(u32 id) { if (id != 0 && id < 0x19c) return 1; return 0; }
s32 ItemMenu_DrawItemRow(O *listPanel, s32 x, s32 y, u32 itemIndex)
{
    s32 unitPrice;
    s32 firstVisibleIndex;
    u32 equippedQuantity;
    u32 ownedQuantity;
    s32 selectedIndex;
    s32 visibleIndex;
    u32 itemId;
    W *listWidget;

    listWidget = listPanel->listWidget;
    if (listWidget == 0) {
        firstVisibleIndex = 0;
    } else {
        firstVisibleIndex = listWidget->fa8 + listWidget->fa2 + listWidget->f9e * listWidget->fa6;
    }
    itemId = gItemMenuControlStateStorage.listState->itemStorage[itemIndex];
    visibleIndex = itemIndex - firstVisibleIndex;
    if (listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listWidget->fa8 + listWidget->fa2 + listWidget->f9e * (listWidget->fa6 + listWidget->fa4);
    }
    if (itemIndex == selectedIndex) {
        UiElement_SetVisibleWithChildren(listPanel->selectionMarker, 1);
    } else {
        UiElement_SetVisibleWithChildren(listPanel->selectionMarker, 0);
    }
    UiText_SetMessage(listPanel->itemNameElement, (u16)(gItemMenuControlStateStorage.listState->itemStorage[itemIndex] + 0x2af8), 0);
    equippedQuantity = Inventory_GetEquippedCount(itemId) & 0xff;
    ownedQuantity = Inventory_GetOwnedCount(itemId) & 0xff;
    if (gItemMenuControlStateStorage.listState->mode == 0) {
        unitPrice = ItemMenu_GetBuyPrice(itemId);
        if (ItemMenu_CheckPurchase(itemId, unitPrice, ownedQuantity) != 0) {
            listPanel->itemNameElement->f8.b27 = 1;
        } else {
            listPanel->itemNameElement->f8.b27 = 0;
        }
    } else if (gItemMenuControlStateStorage.listState->mode == 1) {
        unitPrice = ItemMenu_GetSellPrice(itemId);
        if (ItemMenu_CheckSale(itemId, equippedQuantity, ownedQuantity) != 0) {
            listPanel->itemNameElement->f8.b27 = 1;
        } else {
            listPanel->itemNameElement->f8.b27 = 0;
        }
    } else if (gItemMenuControlStateStorage.listState->mode == 2) {
        unitPrice = ItemMenu_GetBuyPrice(itemId);
        if (ItemMenu_CheckPurchase(itemId, unitPrice, ownedQuantity) == 2 || (((Row *)((u8 *)gItemMenuControlStateStorage.listState + 0x208))[gItemMenuControlStateStorage.listState->categoryIndex].itemFlags[itemIndex] & 1)) {
            listPanel->itemNameElement->f8.b27 = 1;
        } else {
            listPanel->itemNameElement->f8.b27 = 0;
        }
    }
    UiElement_SetVisibleWithChildren(listPanel->f200, 0);
    UiElement_SetVisibleWithChildren(listPanel->priceElement, 1);
    UiElement_SetVisibleWithChildren(listPanel->equippedQuantityElement, 1);
    UiElement_SetVisibleWithChildren(listPanel->ownedQuantityElement, 1);
    UiNumber_SetValue(listPanel->priceElement, 0, unitPrice);
    UiNumber_SetValue(listPanel->equippedQuantityElement, 0, equippedQuantity);
    UiNumber_SetValue(listPanel->ownedQuantityElement, 0, ownedQuantity);
    if (listPanel->f84 == 1) {
        UiImage_QueueTextureUpload(listPanel->iconElement, 0, listPanel->iconTextures[visibleIndex], 0x80);
        if (visibleIndex == (s32)UiList_GetVisibleRowCount(listPanel->listWidget) - 1 || visibleIndex == gItemMenuControlStateStorage.listState->itemCount - 1) {
            listPanel->f84 = 0;
        }
    }
    UiImage_SetPaletteIndex(listPanel->iconElement, ItemIcon_CopyTextureAndGetPaletteIndex(listPanel->iconTextures[visibleIndex], itemId));
    if (inr(itemId) != 0) {
        if (ItemData_GetRecord(itemId)->f5 == 1) {
            UiElement_SetVisibleWithChildren(listPanel->f1e0, 1);
        } else {
            UiElement_SetVisibleWithChildren(listPanel->f1e0, 0);
        }
    } else {
        UiElement_SetVisibleWithChildren(listPanel->f1e0, 0);
    }
    if (gItemMenuControlStateStorage.listState->mode != 1 && ItemMenu_GetEquipmentRowIndicatorFlag(itemId) != 0) {
        listPanel->f1fc->f8.b22 = 1;
    } else {
        listPanel->f1fc->f8.b22 = 0;
    }
    return 1;
}
