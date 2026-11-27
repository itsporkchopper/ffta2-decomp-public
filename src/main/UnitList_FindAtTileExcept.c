#pragma opt_propagation off
#include "types.h"

extern u32 Unit_GetBattleSlotProperty(void *, s32);

void *UnitList_FindAtTileExcept(void **arr, s32 n, s32 a, s32 b, void *skip)
{
    void *s;
    s32 i;
    u8 x;
    u8 y;
    i = 0;
    goto cond;
body:
    if (arr[i] != (s = skip)) {
        x = Unit_GetBattleSlotProperty(arr[i], 0x2e);
        y = Unit_GetBattleSlotProperty(arr[i], 0x2f);
        if (a == x && b == y) {
            return arr[i];
        }
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
