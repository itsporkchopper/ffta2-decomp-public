#include "types.h"

extern u32 UiList_GetVisibleRowCount(u8 *listWidget);
extern void UiObj_SetRect(u8 *object, s32 x, s32 y, u32 width, u32 height);
extern void UiElements_RebuildTextBuffers(u8 *elementStorage);

void UiList_SetVisibleRowCount(u8 *list, s32 rowCount)
{
    u32 previousRows;
    s32 minimumRows;
    u8 *rowRenderObject;
    if (list == 0) {
        return;
    }
    previousRows = UiList_GetVisibleRowCount(list) & 0xff;
    if (previousRows == rowCount) {
        return;
    }
    minimumRows = *(s16 *)(list + 0x98);
    if (minimumRows > rowCount) {
        rowCount = minimumRows;
    }
    if (previousRows == rowCount) {
        return;
    }
    UiObj_SetRect(list, *(s16 *)(list + 0x1c), *(s16 *)(list + 0x1e), *(u16 *)(list + 0x20), (u16)(*(s16 *)(list + 0x96) * rowCount));
    *(u8 *)(*(u8 **)(list + 0x7c) + 0x34) = rowCount;
    rowRenderObject = *(u8 **)(list + 0x7c);
    if (rowRenderObject != 0) {
        UiElements_RebuildTextBuffers(rowRenderObject + 0x24);
    }
}
