#include "item_data.h"
#include "ui_element.h"
#include "ui_list.h"

typedef struct {
    u32 pad : 22;
    u32 f : 1;
} B8;


typedef struct {
    u8 pad[0x90];
    u16 *itemIds;
    u8 *itemFlags;
    u8 pad2[0x1e4 - 0x98];
    u8 *itemIconPixelBuffer;
    UiList *listWidget;
} ItemSelectRowPanelPrefixView;


typedef struct { u32 firstIndicatorEnabled, secondIndicatorEnabled, thirdIndicatorEnabled; } ItemSelectIndicatorVisibilityRow;
typedef struct { ItemSelectIndicatorVisibilityRow rows[4]; } ItemSelectIndicatorVisibilityTable;

const ItemSelectIndicatorVisibilityTable gItemSelectRowIndicatorVisibilityFlags = {{
    {0, 0, 0},
    {1, 0, 0},
    {1, 1, 0},
    {1, 1, 1},
}};

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *destination, u32 itemId);
extern void UiImage_QueueTextureUpload(void *imageElement, s32 uploadIndex, void *source, s32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, s32 paletteIndex);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 z);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern void UiNumber_SetValue(void *numberElement, s32 formatFlags, s32 value);
extern void UiElement_SetVisibleWithChildren(void *element, s32 visible);

u32 ItemSelect_DrawItemListRow(ItemSelectRowPanelPrefixView *listPanel, void *rowElements, s32 unused, u32 itemIndex)
{
    ItemSelectIndicatorVisibilityTable rankIndicatorVisibility = gItemSelectRowIndicatorVisibilityFlags;
    u32 itemId = listPanel->itemIds[itemIndex];
    s32 isSelectedRow = 0;
    u32 itemFlags = listPanel->itemFlags[itemIndex];
    s32 dimItemName = 0;
    ExtendedItemRecord *itemRecord;
    s32 rankIndicatorRowIndex;
    s32 firstVisibleIndex;
    s32 selectedIndex;
    void *iconPixels;
    UiElement *rowElement;
    u32 r;

    itemRecord = SystemData_GetExtendedItemRecord(itemId);
    if (itemRecord == 0) return isSelectedRow;
    if (itemFlags & 1) dimItemName = 1;
    UiElement_FindById(rowElements, 0x2c)->visible = (itemFlags & 2) != 0;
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
    rowElement->dimmed = dimItemName;
    r = Inventory_GetOwnedCount(itemId);
    UiNumber_SetValue(UiElement_FindById(rowElements, 5), 0, r);
    rankIndicatorRowIndex = (s32)itemRecord->unk_05 >= 2 ? (s32)itemRecord->unk_05 - 2 : 0;
    rowElement = UiElement_FindById(rowElements, 9);
    rowElement->visible = rankIndicatorVisibility.rows[rankIndicatorRowIndex].firstIndicatorEnabled;
    rowElement = UiElement_FindById(rowElements, 10);
    rowElement->visible = rankIndicatorVisibility.rows[rankIndicatorRowIndex].secondIndicatorEnabled;
    rowElement = UiElement_FindById(rowElements, 11);
    rowElement->visible = rankIndicatorVisibility.rows[rankIndicatorRowIndex].thirdIndicatorEnabled;
    if (listPanel->listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listPanel->listWidget->columnCount * (listPanel->listWidget->scrollRow + listPanel->listWidget->cursorRow) + (listPanel->listWidget->scrollColumn + listPanel->listWidget->cursorColumn);
    }
    if (itemIndex == selectedIndex) isSelectedRow = 1;
    rowElement = UiElement_FindById(rowElements, 0xd);
    { u32 unselectedIndicatorEnabled; switch (isSelectedRow) { default: unselectedIndicatorEnabled = 0; break; case 0: unselectedIndicatorEnabled = 1; } rowElement->visible = unselectedIndicatorEnabled; }
    UiElement_FindById(rowElements, 0xe)->visible = isSelectedRow;
    UiElement_FindById(rowElements, 1)->visible = isSelectedRow;
    UiElement_FindById(rowElements, 2)->visible = isSelectedRow;
    UiElement_FindById(rowElements, 3)->visible = isSelectedRow;
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 0x11), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 0x17), 0);
    return 1;
}
