#include "item_data.h"
#include "ui_list.h"

typedef struct { u32 a; u32 b; u32 flagsAndWeights; } ShopSellRowElementPrefixView;
typedef struct { u32 a; u8 *shopRuntime; } ShopSellRowGlobalPrefixView;
typedef struct {
    u8 pad[0x88];
    UiList *itemList;
    u8 pad1[4];
    u32 *rowIconBufferAddresses;
    u8 pad2[4];
    u32 selectionMarker;
    ShopSellRowElementPrefixView *selectedRowElement;
    ShopSellRowElementPrefixView *unselectedRowElement;
    u32 ownedCountElement;
    u32 sellPriceElement;
    ShopSellRowElementPrefixView *itemNameTextElement;
    u32 iconImageElement;
    ShopSellRowElementPrefixView *firstRankElement;
    ShopSellRowElementPrefixView *secondRankElement;
    ShopSellRowElementPrefixView *thirdRankElement;
    ShopSellRowElementPrefixView *wc0;
    u32 hc4;
} ShopSellRowWindowPrefixView;

extern ShopSellRowGlobalPrefixView gShop;
extern void UiElement_SetVisibleWithChildren(u32 element, u32 visible);
extern void UiText_SetMessage(ShopSellRowElementPrefixView *textElement, u32 messageId, u32 b);
extern u32 ItemMenu_CanSellItem(u32 itemId);
extern u32 UiColor_Get(u32 colorIndex);
extern void UiText_SetColor(ShopSellRowElementPrefixView *textElement, u32 packedColor);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern u32 ItemMenu_GetSellPrice(u32 itemId);
extern void UiNumber_SetValue(u32 numberElement, u32 formatFlags, u32 value);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(u32 destinationAddress, u32 itemId);
extern void UiImage_QueueTextureUpload(u32 imageElement, u32 uploadIndex, u32 sourceAddress, u32 byteCount);
extern void UiImage_SetPaletteIndex(u32 imageElement, u32 paletteIndex);

static inline s32 calc1(UiList *list)
{
    if (list == 0) {
        return 0;
    }
    return list->columnCount * list->scrollRow + (list->scrollColumn + list->cursorColumn);
}

static inline s32 calc2(UiList *list)
{
    if (list == 0) {
        return 0;
    }
    return list->columnCount * (list->scrollRow + list->cursorRow) + (list->scrollColumn + list->cursorColumn);
}

u32 Shop_DrawSellItemRow(ShopSellRowWindowPrefixView *rowWindow, u32 r1, u32 r2, s32 itemIndex)
{
    u32 itemId;
    s32 visibleItemOffset;
    u32 ownedCountByte;
    u32 sellPrice;
    u32 iconPaletteIndex;

    itemId = *(u16 *)(gShop.shopRuntime + 4 + itemIndex * 2);
    visibleItemOffset = itemIndex - calc1(rowWindow->itemList);
    if (itemIndex == calc2(rowWindow->itemList)) {
        rowWindow->selectedRowElement->flagsAndWeights |= 0x400000;
        rowWindow->unselectedRowElement->flagsAndWeights &= ~0x400000;
        UiElement_SetVisibleWithChildren(rowWindow->selectionMarker, 1);
    } else {
        rowWindow->selectedRowElement->flagsAndWeights &= ~0x400000;
        rowWindow->unselectedRowElement->flagsAndWeights |= 0x400000;
        UiElement_SetVisibleWithChildren(rowWindow->selectionMarker, 0);
    }
    UiText_SetMessage(rowWindow->itemNameTextElement, (u16)(itemId + 0x2af8), 0);
    if (ItemMenu_CanSellItem(itemId) != 0) {
        rowWindow->itemNameTextElement->flagsAndWeights &= ~0x8000000;
        UiText_SetColor(rowWindow->itemNameTextElement, UiColor_Get(0));
    } else {
        rowWindow->itemNameTextElement->flagsAndWeights |= 0x8000000;
        UiText_SetColor(rowWindow->itemNameTextElement, UiColor_Get(0));
    }
    ownedCountByte = (u8)Inventory_GetOwnedCount(itemId);
    sellPrice = ItemMenu_GetSellPrice(itemId);
    UiElement_SetVisibleWithChildren(rowWindow->hc4, 0);
    UiElement_SetVisibleWithChildren(rowWindow->sellPriceElement, 1);
    UiElement_SetVisibleWithChildren(rowWindow->ownedCountElement, 1);
    UiNumber_SetValue(rowWindow->sellPriceElement, 0, sellPrice);
    UiNumber_SetValue(rowWindow->ownedCountElement, 0, ownedCountByte);
    switch (SystemData_GetExtendedItemRecord(itemId)->unk_05) {
    case 0:
    case 1:
    case 2:
    default:
        rowWindow->firstRankElement->flagsAndWeights &= ~0x400000;
        rowWindow->secondRankElement->flagsAndWeights &= ~0x400000;
        rowWindow->thirdRankElement->flagsAndWeights &= ~0x400000;
        break;
    case 3:
        rowWindow->firstRankElement->flagsAndWeights |= 0x400000;
        rowWindow->secondRankElement->flagsAndWeights &= ~0x400000;
        rowWindow->thirdRankElement->flagsAndWeights &= ~0x400000;
        break;
    case 4:
        rowWindow->firstRankElement->flagsAndWeights |= 0x400000;
        rowWindow->secondRankElement->flagsAndWeights |= 0x400000;
        rowWindow->thirdRankElement->flagsAndWeights &= ~0x400000;
        break;
    case 5:
        rowWindow->firstRankElement->flagsAndWeights |= 0x400000;
        rowWindow->secondRankElement->flagsAndWeights |= 0x400000;
        rowWindow->thirdRankElement->flagsAndWeights |= 0x400000;
        break;
    }
    iconPaletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(rowWindow->rowIconBufferAddresses[visibleItemOffset], itemId);
    UiImage_QueueTextureUpload(rowWindow->iconImageElement, 0, rowWindow->rowIconBufferAddresses[visibleItemOffset], 0x80);
    UiImage_SetPaletteIndex(rowWindow->iconImageElement, iconPaletteIndex);
    rowWindow->wc0->flagsAndWeights &= ~0x400000;
    return 1;
}
