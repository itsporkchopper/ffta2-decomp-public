#include "ui_list.h"

extern void UiElements_ClearTextUploadMarks(void *elementStorage);
extern s32 UiList_SetCursorAndScrollFromIndices(UiList *list, s32 firstVisibleIndex, s32 selectedIndex);
extern s32 UiList_UpdateScrollOffset(UiList *list, s32 a, s32 b);
extern void UiList_SendIndexedControlEvent(UiList *list, s32 eventCode);

void UiList_SetScrollAndSelection(UiList *list, s32 firstVisibleIndex, s32 selectedIndex, s32 sendSelectionEvent)
{
    if (list == 0) {
        return;
    }
    if (list != 0 && list->renderObject != 0) {
        UiElements_ClearTextUploadMarks(&list->renderObject->elementStorage);
    }
    if (UiList_SetCursorAndScrollFromIndices(list, firstVisibleIndex, selectedIndex) != 0) {
        UiList_UpdateScrollOffset(list, 0, 0);
    }
    if (sendSelectionEvent != 0) {
        UiList_SendIndexedControlEvent(list, 0x8000);
    }
}
