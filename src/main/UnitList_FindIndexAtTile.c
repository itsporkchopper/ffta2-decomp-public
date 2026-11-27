#include "types.h"
extern void Unit_GetTilePosition(s32 a, u8 *b, u8 *c);
#pragma opt_strength_reduction off
s32 UnitList_FindIndexAtTile(s32 *a, s32 n, u32 x, u32 y)
{
    u8 buf[2];
    s32 i;
    i = 0;
    goto cond;
body:
    Unit_GetTilePosition(a[i], &buf[1], &buf[0]);
    if (buf[1] == x && buf[0] == y) return i;
    i++;
cond:
    if (i < n) goto body;
    return -1;
}
