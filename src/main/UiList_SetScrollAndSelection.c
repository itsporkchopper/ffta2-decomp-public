#include "types.h"

typedef struct UiListSelectionRowRenderPrefixView {
    u8 pad0[0x7c];
    u8 *rowRenderObject;
} UiListSelectionRowRenderPrefixView;

extern void UiElements_ClearTextUploadMarks(void *elementStorage);
extern s32 UiList_SetCursorAndScrollFromIndices(UiListSelectionRowRenderPrefixView *listWidget, s32 firstVisibleIndex, s32 selectedIndex);
extern s32 UiList_UpdateScrollOffset(UiListSelectionRowRenderPrefixView *listWidget, s32 a, s32 b);
extern void UiList_SendIndexedControlEvent(UiListSelectionRowRenderPrefixView *listWidget, s32 eventCode);

void UiList_SetScrollAndSelection(UiListSelectionRowRenderPrefixView *listWidget, s32 firstVisibleIndex, s32 selectedIndex, s32 sendSelectionEvent)
{
    if (listWidget == 0) {
        return;
    }
    if (listWidget != 0 && listWidget->rowRenderObject != 0) {
        UiElements_ClearTextUploadMarks(listWidget->rowRenderObject + 0x24);
    }
    if (UiList_SetCursorAndScrollFromIndices(listWidget, firstVisibleIndex, selectedIndex) != 0) {
        UiList_UpdateScrollOffset(listWidget, 0, 0);
    }
    if (sendSelectionEvent != 0) {
        UiList_SendIndexedControlEvent(listWidget, 0x8000);
    }
}
