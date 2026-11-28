#include "types.h"
typedef struct { u16 messageId; u8 rowKind; u8 quantityByte; } UiEntryResultListRowView;
typedef struct { u32 pad : 22; u32 f : 1; u32 pad2 : 9; } F;
typedef struct { u8 pad[0x88]; UiEntryResultListRowView resultRowsPrefix[1]; } UiEntryResultListRowWindowPrefixView;
typedef struct { u32 a, b; u32 packedElementAttributes; } UiEntryResultRowElementPrefixView;
extern UiEntryResultRowElementPrefixView *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiImage_QueueTextureUpload(void *imageElement, u32 uploadIndex, void *sourcePixels, s32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 c);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiNumber_SetValue(void *numberElement, u32 formatFlags, u32 value);
s32 UiWindow_DrawEntryResultsListRow(UiEntryResultListRowWindowPrefixView *window, void *rowElementStorage, s32 unused, s32 rowIndex)
{
    UiEntryResultListRowView *resultRow = &window->resultRowsPrefix[rowIndex];
    u32 itemIconAndQuantityVisible;
    u8 *itemIconPixels;
    u32 itemIconPaletteIndex;
    UiEntryResultRowElementPrefixView *itemIconElement;
    void *quantityElement;
    itemIconPaletteIndex = (u32)(itemIconPixels = 0);
    switch (resultRow->rowKind) {
    case 0:
        itemIconAndQuantityVisible = 0;
        break;
    case 1:
        itemIconAndQuantityVisible = 1;
        if (((struct { s32 pad : 1; s32 f : 1; s32 pad2 : 30; } *)((u8 *)window + 0xd8))->f != 0) rowIndex--;
        itemIconPaletteIndex = *((u8 *)window + rowIndex + 0xba);
        itemIconPixels = (u8 *)*(u32 *)((u8 *)window + 0xc0) + (rowIndex << 7);
        break;
    }
    itemIconElement = UiElement_FindById(rowElementStorage, 3);
    itemIconElement->packedElementAttributes = (itemIconElement->packedElementAttributes & ~0x400000) | ((itemIconAndQuantityVisible & 1) << 22);
    if (itemIconAndQuantityVisible != 0) {
        UiImage_QueueTextureUpload(itemIconElement, 0, itemIconPixels, 0x80);
        UiImage_SetPaletteIndex(itemIconElement, itemIconPaletteIndex);
    }
    UiText_SetMessage(UiElement_FindById(rowElementStorage, 4), resultRow->messageId, 0);
    quantityElement = UiElement_FindById(rowElementStorage, 5);
    UiElement_SetVisibleWithChildren(quantityElement, itemIconAndQuantityVisible);
    if (itemIconAndQuantityVisible != 0) UiNumber_SetValue(quantityElement, 0, resultRow->quantityByte);
    return 1;
}
