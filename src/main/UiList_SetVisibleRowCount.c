#include "ui_list.h"

extern u32 UiList_GetVisibleRowCount(UiList *list);
extern void UiObj_SetRect(UiList *object, s32 x, s32 y, u32 width, u32 height);
extern void UiElements_RebuildTextBuffers(void *elementStorage);

void UiList_SetVisibleRowCount(UiList *list, s32 rowCount)
{
    u32 previousRows;
    s32 minimumRows;
    UiObj *renderObject;
    if (list == 0) {
        return;
    }
    previousRows = UiList_GetVisibleRowCount(list) & 0xff;
    if (previousRows == rowCount) {
        return;
    }
    minimumRows = list->minimumRowCount;
    if (minimumRows > rowCount) {
        rowCount = minimumRows;
    }
    if (previousRows == rowCount) {
        return;
    }
    UiObj_SetRect(list, list->object.x, list->object.y, list->object.widthBits, (u16)(list->cellHeight * rowCount));
    list->renderObject->elementStorage.cellRowCount = rowCount;
    renderObject = list->renderObject;
    if (renderObject != 0) {
        UiElements_RebuildTextBuffers(&renderObject->elementStorage);
    }
}
