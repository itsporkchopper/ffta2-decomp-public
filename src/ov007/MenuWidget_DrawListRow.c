#include "menu_widget_kinds.h"


extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u32 textureRectIndex);
extern void MenuWidget_ApplyListRowVisibilityPreset(void *elements, u32 presetIndex);
extern u32 MenuWidget_GetListContentKind(u32 presetIndex);
extern u32 MenuWidget_DrawEntryValueListItem(MenuWidgetList *listWindow, void *rowElements, u32 unused, u32 rowIndex);
extern u32 MenuWidget_DrawIndexedMessageRow(MenuWidgetList *window, void *rowElements, u32 unused, u32 rowIndex);
extern u32 MenuWidget_DrawIndexedMessageImageRow(MenuWidgetList *window, void *rowElements, u32 unused, u32 rowIndex);


u32 MenuWidget_DrawListRow(MenuWidgetList *window, void *rowElements, u32 unused, u32 rowIndex)
{
    u32 isSelectedRow = 0;
    UiElement *rowElement;
    u32 selectedIndex;
    UiList *listState;
    if (window == 0) {
        return 0;
    }
    MenuWidget_ApplyListRowVisibilityPreset(rowElements, window->record.contentSelector);
    rowElement = UiElement_FindById(rowElements, 4);
    rowElement->visible = 0;
    rowElement = UiElement_FindById(rowElements, 0x17);
    rowElement->visible = 0;
    rowElement = UiElement_FindById(rowElements, 0x16);
    rowElement->visible = 0;
    rowElement = UiElement_FindById(rowElements, 0x15);
    rowElement->visible = 0;
    rowElement = UiElement_FindById(rowElements, 0x18);
    rowElement->visible = 0;
    rowElement = UiElement_FindById(rowElements, 0x13);
    rowElement->visible = 0;
    switch (MenuWidget_GetListContentKind(window->record.contentSelector)) {
    case 0:
        if (MenuWidget_DrawEntryValueListItem(window, rowElements, unused, rowIndex) == 0) {
            return isSelectedRow;
        }
        break;
    case 1:
        if (MenuWidget_DrawIndexedMessageRow(window, rowElements, unused, rowIndex) == 0) {
            return isSelectedRow;
        }
        break;
    case 2:
        if (MenuWidget_DrawIndexedMessageImageRow(window, rowElements, unused, rowIndex) == 0) {
            return isSelectedRow;
        }
        break;
    }
    listState = window->listState;
    if (listState == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listState->columnCount * (listState->scrollRow + listState->cursorRow) + (listState->scrollColumn + listState->cursorColumn);
    }
    if (rowIndex == selectedIndex) {
        isSelectedRow = 1;
    }
    rowElement = UiElement_FindById(rowElements, 0x14);
    UiImage_SetTextureRectIndex(rowElement, (u8)(isSelectedRow ? 0x25 : 0x24));
    rowElement = UiElement_FindById(rowElements, 1);
    rowElement->visible = isSelectedRow;
    rowElement = UiElement_FindById(rowElements, 2);
    rowElement->visible = isSelectedRow;
    rowElement = UiElement_FindById(rowElements, 3);
    rowElement->visible = isSelectedRow;
    return 1;
}
