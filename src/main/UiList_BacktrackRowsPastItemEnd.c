#include "types.h"

typedef struct UiListRowBacktrackPrefixView {
    u8 pad0[0x9e];
    s16 columnCount;
    s16 itemCount;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} UiListRowBacktrackPrefixView;

s32 UiList_BacktrackRowsPastItemEnd(UiListRowBacktrackPrefixView *listWidget, s32 changed)
{
    s32 selectedIndex;
    s32 itemCount;
    s32 t;
    goto cond;
body:
    if (listWidget->cursorRow > 0) {
        listWidget->cursorRow--;
    } else {
        if (listWidget->scrollRow <= 0) {
            goto done;
        }
        listWidget->scrollRow--;
    }
next:
    changed = 1;
cond:
    if (listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listWidget->scrollColumn + listWidget->cursorColumn + listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow);
    }
    if (listWidget != 0) {
        itemCount = listWidget->itemCount;
    } else {
        itemCount = 0;
    }
    if (selectedIndex > itemCount - 1) goto body;
done:
    return changed;
}
