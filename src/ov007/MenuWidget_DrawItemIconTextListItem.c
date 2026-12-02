#include "menu_widget_kinds.h"

extern UiElement *UiElement_FindById(u8 *elementStorage, u32 elementId);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(u8 *textureDestination, u32 itemId);
extern void UiImage_QueueTextureUpload(UiElement *image, u32 uploadIndex, u8 *sourceAddress, u32 byteCount);
extern void UiImage_SetPaletteIndex(UiElement *imageElement, u32 paletteIndex);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 b);

BOOL MenuWidget_DrawItemIconTextListItem(MenuWidgetItemIconTextList *window, u8 *elementStorage, u32 unused, s32 itemIndex)
{
    MenuWidgetItemIconTextRow *row;
    UiElement *iconElement;
    u32 iconVisible;

    if (window->entryId == MENU_WIDGET_ITEM_ICON_TEXT_LIST_NO_ENTRY) {
        return 0;
    }
    row = &window->rows[itemIndex];
    switch (row->iconMode) {
    case 0:
        iconVisible = 0;
        break;
    case 1:
        iconVisible = 1;
        break;
    }
    iconElement = UiElement_FindById(elementStorage, 3);
    iconElement->visible = iconVisible;
    if (iconVisible) {
        UiList *rowList = window->rowList;
        s32 iconSlotBaseIndex;
        u8 *iconTextureSlot;
        u32 paletteIndex;
        if (rowList == 0) {
            iconSlotBaseIndex = 0;
        } else {
            iconSlotBaseIndex = rowList->scrollColumn + rowList->cursorColumn + rowList->columnCount * rowList->scrollRow;
        }
        iconTextureSlot = window->iconTextureBuffer + (itemIndex - iconSlotBaseIndex) * MENU_WIDGET_ITEM_ICON_TEXTURE_SLOT_SIZE;
        paletteIndex = (u8)ItemIcon_CopyTextureAndGetPaletteIndex(iconTextureSlot, row->itemId);
        UiImage_QueueTextureUpload(iconElement, 0, iconTextureSlot, MENU_WIDGET_ITEM_ICON_TEXTURE_SLOT_SIZE);
        UiImage_SetPaletteIndex(iconElement, paletteIndex);
    }
    UiText_SetMessage(UiElement_FindById(elementStorage, 4), row->messageId, 0);
    return 1;
}
