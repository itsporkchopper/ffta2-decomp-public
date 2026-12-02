#include "ui_list.h"

extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern void UiObj_SetRect(UiObj *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiList_GetVisibleRowCount(UiList *list);
extern s32 UiList_GetRowsForHeight(UiList *list, s32 height);
extern void UiList_SetVisibleRowCount(UiList *list, s32 rowCount);
extern void UiList_RebuildHitRects(UiList *list, void *hitRects, u32 elementId, s32 skipHitRectPopulation);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);

void UiList_ConfigureGrid(UiList *list, s32 columnCount, s32 itemCount, s32 skipViewRefresh)
{
    UiObj *renderObject;
    u32 previousVisibleRows;
    u32 newVisibleRows;
    if (list == 0) {
        return;
    }
    renderObject = list->renderObject;
    list->itemCount = itemCount;
    list->columnCount = columnCount;
    list->rowCount = _s32_div_f(itemCount + list->columnCount - 1, list->columnCount);
    UiObj_SetRect(renderObject, 0, 0, (u16)(list->cellWidth * list->columnCount), (u16)(list->cellHeight * list->rowCount));
    previousVisibleRows = UiList_GetVisibleRowCount(list) & 0xff;
    if (list->viewportHeightLimit > renderObject->heightBits) {
        newVisibleRows = UiList_GetRowsForHeight(list, renderObject->heightBits);
    } else {
        newVisibleRows = UiList_GetRowsForHeight(list, list->viewportHeightLimit);
    }
    newVisibleRows &= 0xff;
    if (skipViewRefresh != 0) {
        return;
    }
    if (previousVisibleRows != newVisibleRows) {
        UiList_SetVisibleRowCount(list, newVisibleRows);
    }
    if ((s32)UiList_GetVisibleRowCount(list) >= list->rowCount) {
        list->hasScrollableRows = 0;
    } else {
        list->hasScrollableRows = 1;
    }
    if (list->hitRects != 0) {
        UiList_RebuildHitRects(list, list->hitRects, list->hitElementId, list->skipHitRectPopulation);
    }
    if (list != 0 && list->renderObject != 0) {
        UiElements_ClearTextUploadMarks(&list->renderObject->elementStorage);
    }
}
