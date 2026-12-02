#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad[0x8a];
    u16 itemCount;
    u8 pad2[4];
    u16 *itemIds;
    u8 pad3[0x1e8 - 0x94];
    UiList *listWidget;
} ItemSelectSelectedItemPanelAccess;

u32 ItemSelect_GetSelectedItem(ItemSelectSelectedItemPanelAccess *listPanel)
{
    UiList *listWidget;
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
