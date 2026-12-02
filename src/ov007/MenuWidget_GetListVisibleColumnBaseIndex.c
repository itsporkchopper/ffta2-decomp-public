#include "menu_widget_kinds.h"


static inline s32 calc(UiList *listState)
{
    if (listState == 0) {
        return 0;
    }
    return listState->columnCount * listState->scrollRow + (listState->scrollColumn + listState->cursorColumn);
}

s32 MenuWidget_GetListVisibleColumnBaseIndex(MenuWidgetList *window)
{
    UiList *listState;
    if (window == 0) {
        return 0;
    }
    listState = window->listState;
    if (listState == 0) {
        return 0;
    }
    return calc(listState);
}
