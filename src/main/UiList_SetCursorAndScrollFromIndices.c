#include "types.h"

typedef struct UiListCursorAndScrollPrefixView {
    u8 pad0[0x9c];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} UiListCursorAndScrollPrefixView;

extern u32 UiList_GetVisibleRowCount(UiListCursorAndScrollPrefixView *listWidget);
extern u32 UiList_GetVisibleColumnCount(UiListCursorAndScrollPrefixView *listWidget);

s32 UiList_SetCursorAndScrollFromIndices(UiListCursorAndScrollPrefixView *listWidget, s32 firstVisibleIndex, s32 selectedIndex)
{
    s32 visibleRowCount = (s16)UiList_GetVisibleRowCount(listWidget);
    s32 visibleColumnCount = (s16)UiList_GetVisibleColumnCount(listWidget);
    s32 itemCount = listWidget->itemCount;
    s32 clampedFirstVisibleIndex;
    s32 clampedSelectedIndex;
    s32 columnCount;
    s16 selectedColumn;
    s16 selectedRow;
    s32 xq;
    s32 s;
    if (itemCount == 0) {
        listWidget->scrollRow = 0;
        listWidget->cursorRow = 0;
        listWidget->scrollColumn = 0;
        listWidget->cursorColumn = 0;
        return 1;
    }
    if (selectedIndex < firstVisibleIndex) {
        selectedIndex = firstVisibleIndex;
    }
    if (firstVisibleIndex < 0) {
        clampedFirstVisibleIndex = 0;
    } else {
        clampedFirstVisibleIndex = itemCount - 1;
        if (firstVisibleIndex <= clampedFirstVisibleIndex) {
            clampedFirstVisibleIndex = firstVisibleIndex;
        }
    }
    if (selectedIndex < 0) {
        clampedSelectedIndex = 0;
    } else {
        clampedSelectedIndex = itemCount - 1;
        if (selectedIndex <= clampedSelectedIndex) {
            clampedSelectedIndex = selectedIndex;
        }
    }
    if (visibleRowCount > listWidget->rowCount) {
        visibleRowCount = listWidget->rowCount;
    }
    if (visibleColumnCount > listWidget->columnCount) {
        visibleColumnCount = listWidget->columnCount;
    }
    listWidget->scrollColumn = clampedFirstVisibleIndex % listWidget->columnCount;
    listWidget->scrollRow = clampedFirstVisibleIndex / listWidget->columnCount;
    columnCount = listWidget->columnCount;
    selectedColumn = clampedSelectedIndex % columnCount;
    selectedRow = clampedSelectedIndex / columnCount;
    xq = listWidget->scrollRow;
    s = xq + visibleRowCount;
    if (s > listWidget->rowCount) {
        listWidget->scrollRow = listWidget->rowCount - visibleRowCount;
        listWidget->cursorRow = visibleRowCount - 1;
    } else if (selectedRow <= s - 1) {
        listWidget->cursorRow = selectedRow - xq;
    } else {
        listWidget->cursorRow = visibleRowCount - 1;
        listWidget->scrollRow = selectedRow - listWidget->cursorRow;
    }
    xq = listWidget->scrollColumn;
    s = xq + visibleColumnCount;
    if (s > listWidget->columnCount) {
        listWidget->scrollColumn = listWidget->columnCount - visibleColumnCount;
        listWidget->cursorColumn = visibleColumnCount - 1;
        return 1;
    }
    if (selectedColumn > s - 1) {
        listWidget->cursorColumn = visibleColumnCount - 1;
        listWidget->scrollColumn = selectedRow - listWidget->cursorColumn;
        return 1;
    }
    listWidget->cursorColumn = selectedColumn - xq;
    return 1;
}
