#include "types.h"

typedef struct UiHeightView {
    u8 pad0[0x22];
    u16 height;
} UiHeightView;

typedef struct UiListGridView {
    u8 pad0[0x7c];
    UiHeightView *child;
    u8 pad80[0xc];
    void *hitRects;
    u8 pad90[2];
    u16 h92;
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    u8 pada2[8];
    s16 haa;
    u8 padac[0x12];
} UiListGridView;

extern s32 _s32_div_f(s32 a, s32 b);
extern void UiObj_SetRect(UiHeightView *t, s32 a, s32 b, u32 c, u32 d);
extern u32 UiList_GetVisibleRowCount(UiListGridView *o);
extern s32 UiList_GetRowsForHeight(UiListGridView *o, s32 n);
extern void UiList_SetVisibleRowCount(UiListGridView *o, s32 n);
extern void UiList_RebuildHitRects(UiListGridView *o, void *p, u32 a, s32 b);
extern void UiElements_ClearTextUploadMarks(void *p);

void UiList_ConfigureGrid(UiListGridView *list, s32 columnCount, s32 itemCount, s32 c)
{
    UiHeightView *child;
    u32 previousVisibleRows;
    u32 newVisibleRows;
    if (list == 0) {
        return;
    }
    child = list->child;
    list->itemCount = itemCount;
    list->columnCount = columnCount;
    list->rowCount = _s32_div_f(itemCount + list->columnCount - 1, list->columnCount);
    UiObj_SetRect(child, 0, 0, (u16)(list->cellWidth * list->columnCount), (u16)(list->cellHeight * list->rowCount));
    previousVisibleRows = UiList_GetVisibleRowCount(list) & 0xff;
    if (list->h92 > child->height) {
        newVisibleRows = UiList_GetRowsForHeight(list, child->height);
    } else {
        newVisibleRows = UiList_GetRowsForHeight(list, list->h92);
    }
    newVisibleRows &= 0xff;
    if (c != 0) {
        return;
    }
    if (previousVisibleRows != newVisibleRows) {
        UiList_SetVisibleRowCount(list, newVisibleRows);
    }
    if ((s32)UiList_GetVisibleRowCount(list) >= list->rowCount) {
        list->haa = 0;
    } else {
        list->haa = 1;
    }
    if (list->hitRects != 0) {
        UiList_RebuildHitRects(list, list->hitRects, *(u16 *)((u8 *)list + 0xbc), ((s32)(*(u32 *)((u8 *)list + 0xc4) << 19)) >> 31);
    }
    if (list != 0 && list->child != 0) {
        UiElements_ClearTextUploadMarks((u8 *)list->child + 0x24);
    }
}
