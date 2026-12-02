#include "menu_widget_kinds.h"
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 UiList_GetVisibleRowCount(UiList *list);
extern void UiList_SetVisibleRowCount(UiList *list, s32 rowCount);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, u32 textBufferSlotBlockCount);
extern void UiList_SetItemDrawCallback(UiList *listState, void *drawCallback);
extern u8 MenuWidget_CollectStringSegments(u32 stringTable, u32 *out, u32 max);
extern u32 MenuWidget_DrawStringListRow(void);
void MenuWidget_SetupStringList(MenuWidgetContentLists *window, u32 stringTable, u32 c) {
    u8 *childWindow;
    UiChildListElement *listElement = UiElement_FindById(&window->widget.object.elementStorage, 0x16);
    window->stringList = listElement->childList;
    if (window->stringListVisibleRowCount == 0) {
        window->stringListVisibleRowCount = UiList_GetVisibleRowCount(window->stringList);
        window->stringList->minimumRowCount = 0;
        UiList_SetVisibleRowCount(window->stringList, 0);
    }
    childWindow = window->stringList ? (u8 *)window->stringList->renderObject : 0;
    if (childWindow != 0) {
        UiElements_SetTextBufferSlotBlockCount(&((UiObj *)childWindow)->elementStorage, 0x3e);
    }
    UiList_SetItemDrawCallback(window->stringList, MenuWidget_DrawStringListRow);
    if (window->contentMode == 0) {
        window->stringSegmentCount = MenuWidget_CollectStringSegments(stringTable, window->stringSegments, MENU_WIDGET_CONTENT_STRING_SEGMENT_COUNT);
        window->stringTextAux = c;
    }
}
