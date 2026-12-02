#include "menu_widget_kinds.h"

u32 MenuWidget_GetContentPreviewSelectedIndex(MenuWidgetContentLists *window)
{
    UiList *previewListState;
    u32 selectedIndex;
    if (window == 0) {
        return 0;
    }
    previewListState = window->previewList;
    if (previewListState == 0) {
        return 0;
    }
    if (previewListState != 0) {
        selectedIndex = previewListState->columnCount * (previewListState->scrollRow + previewListState->cursorRow) + (previewListState->scrollColumn + previewListState->cursorColumn);
    }
    return (u8)selectedIndex;
}
