#include "menu_widget_kinds.h"
extern void *UiElement_FindById(void *elementTable, u32 elementId);
extern void UiImage_QueueTextureUpload(void *imageElement, u32 uploadIndex, u32 sourceAddress, u32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiNumber_UpdateDigitImages(void *digitImages, u32 digitRectBase, u32 fieldWidth, u32 formatFlags, u32 value);

u32 MenuWidget_DrawIconTextListItem(MenuWidgetContentLists *contentWindow, void *rowElements, u32 unused, u32 rowIndex) {
    MenuWidgetContentIconTextRow *row;
    u32 iconAndValueVisible;
    u32 iconTextureAddress = 0;
    u32 iconPaletteIndex = 0;
    UiElement *element;
    if (!contentWindow->viewFlags.contentViewEnabled) {
        return 0;
    }
    if (contentWindow->viewIndex != 2) {
        return 0;
    }
    row = &contentWindow->iconTextRows[rowIndex];
    switch (row->rowKind) {
    case 0:
        iconAndValueVisible = 0;
        break;
    case 1:
        if (contentWindow->viewFlags.hasLeadingTextRow) {
            rowIndex--;
        }
        iconTextureAddress = (u32)contentWindow->iconTextureBuffer + rowIndex * 0x80;
        iconPaletteIndex = contentWindow->iconPaletteIndices[rowIndex];
        iconAndValueVisible = 1;
        break;
    }
    if (contentWindow->viewFlags.contentElementsHidden) {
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
    if (contentWindow->viewFlags.contentElementsHidden) {
        element->visible = 0;
    }
    UiElement_SetVisibleWithChildren(UiElement_FindById(rowElements, 5), iconAndValueVisible);
    if (iconAndValueVisible) {
        UiNumber_UpdateDigitImages(UiElement_FindById(rowElements, 6), 0x18, 2, 0, row->displayedValue);
    }
    if (contentWindow->viewFlags.contentElementsHidden) {
        element = UiElement_FindById(rowElements, 0);
        element->visible = 0;
        element = UiElement_FindById(rowElements, 1);
        element->visible = 0;
        element = UiElement_FindById(rowElements, 2);
        element->visible = 0;
    }
    return 1;
}
