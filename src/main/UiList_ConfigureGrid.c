#include "types.h"

typedef struct UiHeightView {
    u8 pad0[0x22];
    u16 height;
} UiHeightView;

typedef struct UiListGridView {
    u8 pad0[0x7c];
    UiHeightView *rowRenderObject;
    u8 pad80[0xc];
    void *hitRects;
    u8 pad90[2];
    u16 viewportHeightLimit;
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    u8 pada2[8];
    s16 hasScrollableRows;
    u8 padac[0x12];
} UiListGridView;

extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern void UiObj_SetRect(UiHeightView *object, s32 x, s32 y, u32 width, u32 height);
extern u32 UiList_GetVisibleRowCount(UiListGridView *listWidget);
extern s32 UiList_GetRowsForHeight(UiListGridView *listWidget, s32 height);
extern void UiList_SetVisibleRowCount(UiListGridView *listWidget, s32 rowCount);
extern void UiList_RebuildHitRects(UiListGridView *listWidget, void *hitRects, u32 elementId, s32 skipHitRectPopulation);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);

void UiList_ConfigureGrid(UiListGridView *list, s32 columnCount, s32 itemCount, s32 skipViewRefresh)
{
    UiHeightView *rowRenderObject;
    u32 previousVisibleRows;
    u32 newVisibleRows;
    if (list == 0) {
        return;
    }
    rowRenderObject = list->rowRenderObject;
    list->itemCount = itemCount;
    list->columnCount = columnCount;
    list->rowCount = _s32_div_f(itemCount + list->columnCount - 1, list->columnCount);
    UiObj_SetRect(rowRenderObject, 0, 0, (u16)(list->cellWidth * list->columnCount), (u16)(list->cellHeight * list->rowCount));
    previousVisibleRows = UiList_GetVisibleRowCount(list) & 0xff;
    if (list->viewportHeightLimit > rowRenderObject->height) {
        newVisibleRows = UiList_GetRowsForHeight(list, rowRenderObject->height);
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
        UiList_RebuildHitRects(list, list->hitRects, *(u16 *)((u8 *)list + 0xbc), ((s32)(*(u32 *)((u8 *)list + 0xc4) << 19)) >> 31);
    }
    if (list != 0 && list->rowRenderObject != 0) {
        UiElements_ClearTextUploadMarks((u8 *)list->rowRenderObject + 0x24);
    }
}
