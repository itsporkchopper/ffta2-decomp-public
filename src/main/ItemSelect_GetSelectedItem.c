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
    u8 pad[0x8a];
    u16 itemCount;
    u8 pad2[4];
    u16 *itemIds;
    u8 pad3[0x1e8 - 0x94];
    ItemSelectListCursorPrefixView *listWidget;
} ItemSelectSelectedItemPanelAccess;

u32 ItemSelect_GetSelectedItem(ItemSelectSelectedItemPanelAccess *listPanel)
{
    ItemSelectListCursorPrefixView *listWidget;
    s32 selectedIndex;

    if (listPanel == 0) return 0;
    listWidget = listPanel->listWidget;
    if (listWidget == 0) return 0;
    if (listPanel->itemCount == 0) return 0xffff;
    if (listWidget == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
    }
    return listPanel->itemIds[selectedIndex];
}
