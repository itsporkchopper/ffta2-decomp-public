#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad[0x1e8];
    UiList *listWidget;
} ItemSelectFirstVisiblePanelAccess;

s32 ItemSelect_GetFirstVisibleIndex(ItemSelectFirstVisiblePanelAccess *listPanel)
{
    UiList *listWidget;

    if (listPanel == 0) return 0;
    listWidget = listPanel->listWidget;
    if (listWidget == 0) return 0;
    if (listWidget == 0) return 0;
    return listWidget->columnCount * listWidget->scrollRow + (listWidget->scrollColumn + listWidget->cursorColumn);
}
