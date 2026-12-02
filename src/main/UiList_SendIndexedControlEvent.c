#include "ui_list.h"

extern s32 UiObj_SendControlEvent(void *receiver, s32 eventCode, s32 eventValue);

s32 UiList_SendIndexedControlEvent(UiList *list, s32 eventCode)
{
    UiObj *owner;
    s32 selectionIndex;
    if (list != 0 && (owner = list->owner) != 0) {
        if (list == 0) {
            selectionIndex = 0;
        } else {
            s32 scrollColumn = list->scrollColumn;
            s32 cursorColumn = list->cursorColumn;
            s32 scrollRow = list->scrollRow;
            s32 cursorRow = list->cursorRow;
            s32 columnCount = list->columnCount;
            selectionIndex = columnCount * (scrollRow + cursorRow) + (scrollColumn + cursorColumn);
        }
        return UiObj_SendControlEvent(owner, eventCode, selectionIndex);
    }
    return 0;
}
