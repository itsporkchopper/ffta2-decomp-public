#include "types.h"
typedef struct {
    u32 pad0[2];
    u32 pad : 22;
    u32 visible : 1;
} MenuWidgetIconTextElementVisibilityView;
typedef struct {
    u8 pad[0x87];
    u8 viewIndex;
    u8 pad2[0x2e0 - 0x88];
    u8 iconPaletteIndices[4];
    u8 pad3[0x2e8 - 0x2e4];
    u32 iconTextureBufferAddress;
    s32 hasLeadingTextRow : 1;
    s32 contentViewEnabled : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 hideIconTextRowElements : 1;
    u8 pad4[0x2f4 - 0x2f0];
    u8 iconTextRowStorageBase[1];
} MenuWidgetIconTextDrawAccessView;
typedef struct {
    u16 messageId;
    u8 rowKind;
    u8 displayedValue;
} MenuWidgetIconTextDrawRow;
extern void *UiElement_FindById(void *elementTable, u32 elementId);
extern void UiImage_QueueTextureUpload(void *imageElement, u32 uploadIndex, u32 sourceAddress, u32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiNumber_UpdateDigitImages(void *digitImages, u32 digitRectBase, u32 fieldWidth, u32 formatFlags, u32 value);

u32 MenuWidget_DrawIconTextListItem(MenuWidgetIconTextDrawAccessView *contentWindow, void *rowElements, u32 c, u32 rowIndex) {
    MenuWidgetIconTextDrawRow *row;
    u32 iconAndValueVisible;
    u32 iconTextureAddress = 0;
    u32 iconPaletteIndex = 0;
    MenuWidgetIconTextElementVisibilityView *element;
    if (!contentWindow->contentViewEnabled) {
        return 0;
    }
    if (contentWindow->viewIndex != 2) {
        return 0;
    }
    row = (MenuWidgetIconTextDrawRow *)(contentWindow->iconTextRowStorageBase + rowIndex * 4);
    switch (row->rowKind) {
    case 0:
        iconAndValueVisible = 0;
        break;
    case 1:
        if (contentWindow->hasLeadingTextRow) {
            rowIndex--;
        }
        iconTextureAddress = contentWindow->iconTextureBufferAddress + rowIndex * 0x80;
        iconPaletteIndex = contentWindow->iconPaletteIndices[rowIndex];
        iconAndValueVisible = 1;
        break;
    }
    if (contentWindow->hideIconTextRowElements) {
        iconAndValueVisible = 0;
    }
    element = UiElement_FindById(rowElements, 3);
    element->visible = iconAndValueVisible;
    if (iconAndValueVisible) {
        UiImage_QueueTextureUpload(element, 0, iconTextureAddress, 0x80);
        UiImage_SetPaletteIndex(element, iconPaletteIndex);
    }
    element = UiElement_FindById(rowElements, 4);
    UiText_SetMessage(element, row->messageId, 0);
    if (contentWindow->hideIconTextRowElements) {
        element->visible = 0;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 5), iconAndValueVisible);
    if (iconAndValueVisible) {
        UiNumber_UpdateDigitImages(UiElement_FindById(rowElements, 6), 0x18, 2, 0, row->displayedValue);
    }
    if (contentWindow->hideIconTextRowElements) {
        element = UiElement_FindById(rowElements, 0);
        element->visible = 0;
        element = UiElement_FindById(rowElements, 1);
        element->visible = 0;
        element = UiElement_FindById(rowElements, 2);
        element->visible = 0;
    }
    return 1;
}
