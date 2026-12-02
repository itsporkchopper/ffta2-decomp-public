#include "menu_widget_kinds.h"


extern u32 MenuWidget_GetListContentKind(u32 presetCode);

static inline u32 calc(UiList *indexState)
{
    if (indexState == 0) {
        return 0;
    }
    return indexState->columnCount * (indexState->scrollRow + indexState->cursorRow) + (indexState->scrollColumn + indexState->cursorColumn);
}

u32 MenuWidget_GetListPayloadValue(MenuWidgetList *window)
{
    UiList *indexState;
    u32 payloadIndex;
    if (window == 0) {
        return 0;
    }
    indexState = window->listState;
    if (indexState == 0) {
        return 0;
    }
    payloadIndex = calc(indexState);
    switch (MenuWidget_GetListContentKind(window->record.contentSelector)) {
    case 0:
        return ((u16 *)window->record.values)[payloadIndex];
    case 1:
    case 2:
        return *(u8 *)(payloadIndex + (u32)window->record.values);
    default:
        return 0;
    }
}
