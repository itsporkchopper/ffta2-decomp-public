#include "ui_list.h"

extern void UiList_SetVisibleRowCount(UiList *list, s32 n);
extern void UiList_ConfigureGrid(UiList *list, s32 columnCount, s32 itemCount, s32 skipViewRefresh);

void UiList_ConfigureMinimumRowsAndItemCount(UiList *list, u16 n)
{
    UiLayoutHeader *cellLayout = list->cellLayout;
    if (cellLayout == 0) {
        return;
    }
    list->object.heightBits = cellLayout->height * n;
    list->viewportHeightLimit = list->object.heightBits;
    list->minimumRowCount = n;
    UiList_SetVisibleRowCount(list, n);
    UiList_ConfigureGrid(list, list->columnCount, n, 0);
}
