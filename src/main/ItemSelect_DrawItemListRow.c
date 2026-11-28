#include "types.h"

typedef struct {
    u32 pad : 22;
    u32 f : 1;
} B8;

typedef struct {
    u8 pad[8];
    u32 f8_pad : 22;
    u32 enabled : 1;
    u32 f8_pad2 : 4;
    u32 halfIntensity : 1;
} ItemSelectRowElementFlagsView;

typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pad2[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} ItemSelectRowListPrefixView;

typedef struct {
    u8 pad[0x90];
    u16 *itemIds;
    u8 *itemFlags;
    u8 pad2[0x1e4 - 0x98];
    u8 *itemIconPixelBuffer;
    ItemSelectRowListPrefixView *listWidget;
} ItemSelectRowPanelPrefixView;

typedef struct { u8 pad[5]; u8 b5; } ItemSelectExtendedItemPrefixView;

typedef struct { u32 firstIndicatorEnabled, secondIndicatorEnabled, thirdIndicatorEnabled; } ItemSelectIndicatorVisibilityRow;
typedef struct { ItemSelectIndicatorVisibilityRow rows[4]; } ItemSelectIndicatorVisibilityTable;

extern const ItemSelectIndicatorVisibilityTable gItemSelectRowIndicatorVisibilityFlags;

extern ItemSelectExtendedItemPrefixView *SystemData_GetExtendedItemRecord(u32 itemId);
extern ItemSelectRowElementFlagsView *UiElement_FindById(void *elementStorage, u32 id);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *destination, u32 itemId);
extern void UiImage_QueueTextureUpload(void *imageElement, s32 uploadIndex, void *source, s32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, s32 paletteIndex);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 z);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern void UiNumber_SetValue(void *numberElement, s32 formatFlags, s32 value);
extern void UiElement_SetVisibleWithChildren(void *element, s32 visible);

u32 ItemSelect_DrawItemListRow(ItemSelectRowPanelPrefixView *listPanel, void *rowElements, s32 unused, u32 itemIndex)
{
    ItemSelectIndicatorVisibilityTable indicatorVisibility = gItemSelectRowIndicatorVisibilityFlags;
    u32 itemId = listPanel->itemIds[itemIndex];
    s32 isSelectedRow = 0;
    u32 itemFlags = listPanel->itemFlags[itemIndex];
    s32 dimItemName = 0;
    ItemSelectExtendedItemPrefixView *itemRecord;
    s32 indicatorVariantIndex;
    s32 firstVisibleIndex;
    s32 selectedIndex;
    void *iconPixels;
    ItemSelectRowElementFlagsView *rowElement;
    u32 r;

    itemRecord = SystemData_GetExtendedItemRecord(itemId);
    if (itemRecord == 0) return isSelectedRow;
    if (itemFlags & 1) dimItemName = 1;
    UiElement_FindById(rowElements, 0x2c)->enabled = (itemFlags & 2) != 0;
    if (listPanel->listWidget == 0) {
        firstVisibleIndex = 0;
    } else {
        firstVisibleIndex = listPanel->listWidget->columnCount * listPanel->listWidget->scrollRow + (listPanel->listWidget->scrollColumn + listPanel->listWidget->cursorColumn);
    }
    iconPixels = listPanel->itemIconPixelBuffer + ((itemIndex - firstVisibleIndex) << 7);
    r = ItemIcon_CopyTextureAndGetPaletteIndex(iconPixels, itemId) & 0xff;
    rowElement = UiElement_FindById(rowElements, 0x10);
    UiImage_QueueTextureUpload(rowElement, 0, iconPixels, 0x80);
    UiImage_SetPaletteIndex(rowElement, r);
    rowElement = UiElement_FindById(rowElements, 4);
    UiText_SetMessage(rowElement, (u16)(itemId + 0x2af8), 0);
    rowElement->halfIntensity = dimItemName;
    r = Inventory_GetOwnedCount(itemId);
    UiNumber_SetValue(UiElement_FindById(rowElements, 5), 0, r);
    indicatorVariantIndex = (s32)itemRecord->b5 >= 2 ? (s32)itemRecord->b5 - 2 : 0;
    rowElement = UiElement_FindById(rowElements, 9);
    rowElement->enabled = indicatorVisibility.rows[indicatorVariantIndex].firstIndicatorEnabled;
    rowElement = UiElement_FindById(rowElements, 10);
    rowElement->enabled = indicatorVisibility.rows[indicatorVariantIndex].secondIndicatorEnabled;
    rowElement = UiElement_FindById(rowElements, 11);
    rowElement->enabled = indicatorVisibility.rows[indicatorVariantIndex].thirdIndicatorEnabled;
    if (listPanel->listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listPanel->listWidget->columnCount * (listPanel->listWidget->scrollRow + listPanel->listWidget->cursorRow) + (listPanel->listWidget->scrollColumn + listPanel->listWidget->cursorColumn);
    }
    if (itemIndex == selectedIndex) isSelectedRow = 1;
    rowElement = UiElement_FindById(rowElements, 0xd);
    { u32 unselectedIndicatorEnabled; switch (isSelectedRow) { default: unselectedIndicatorEnabled = 0; break; case 0: unselectedIndicatorEnabled = 1; } rowElement->enabled = unselectedIndicatorEnabled; }
    UiElement_FindById(rowElements, 0xe)->enabled = isSelectedRow;
    UiElement_FindById(rowElements, 1)->enabled = isSelectedRow;
    UiElement_FindById(rowElements, 2)->enabled = isSelectedRow;
    UiElement_FindById(rowElements, 3)->enabled = isSelectedRow;
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 0x11), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 0x17), 0);
    return 1;
}
