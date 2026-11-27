#include "types.h"

extern void UiList_SetVisibleRowCount(u8 *o, s32 n);
extern void UiList_ConfigureGrid(u8 *o, s32 a, s32 b, s32 c);

void UiList_ConfigureMinimumRowsAndItemCount(u8 *o, u16 n)
{
    u8 *p = *(u8 **)(o + 0x88);
    if (p == 0) {
        return;
    }
    *(u16 *)(o + 0x22) = *(u16 *)(p + 0xa) * n;
    *(u16 *)(o + 0x92) = *(u16 *)(o + 0x22);
    *(u16 *)(o + 0x98) = n;
    UiList_SetVisibleRowCount(o, n);
    UiList_ConfigureGrid(o, *(s16 *)(o + 0x9e), n, 0);
}
