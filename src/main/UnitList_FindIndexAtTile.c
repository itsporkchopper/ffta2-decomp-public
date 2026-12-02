#include "types.h"
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
#pragma opt_strength_reduction off
s32 UnitList_FindIndexAtTile(s32 *units, s32 n, u32 x, u32 y)
{
    u8 buf[2];
    s32 i;
    i = 0;
    goto cond;
body:
    Unit_GetTilePosition(units[i], &buf[1], &buf[0]);
    if (buf[1] == x && buf[0] == y) return i;
    i++;
cond:
    if (i < n) goto body;
    return -1;
}
