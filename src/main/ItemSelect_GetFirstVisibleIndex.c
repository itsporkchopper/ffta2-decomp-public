#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pad2[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} ItemSelectListCursorPrefixView;

typedef struct {
    u8 pad[0x1e8];
    ItemSelectListCursorPrefixView *listWidget;
} ItemSelectFirstVisiblePanelAccess;

s32 ItemSelect_GetFirstVisibleIndex(ItemSelectFirstVisiblePanelAccess *listPanel)
{
    ItemSelectListCursorPrefixView *listWidget;

    if (listPanel == 0) return 0;
    listWidget = listPanel->listWidget;
    if (listWidget == 0) return 0;
    if (listWidget == 0) return 0;
    return listWidget->columnCount * listWidget->scrollRow + (listWidget->scrollColumn + listWidget->cursorColumn);
}
