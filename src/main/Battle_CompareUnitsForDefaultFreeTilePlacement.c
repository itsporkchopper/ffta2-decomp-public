#include "types.h"
extern u8 *Unit_GetBattleSlotProperty(u32 o, s32 k);
s32 Battle_CompareUnitsForDefaultFreeTilePlacement(u32 *a, u32 *b)
{
    u32 x = *a;
    u32 y = *b;
    u8 *p, *q;
    s32 u, v;
    if (x == y) return 0;
    if (x == 0) return 1;
    if (y == 0) return -1;
    p = Unit_GetBattleSlotProperty(x, 0x45);
    q = Unit_GetBattleSlotProperty(y, 0x45);
    v = q[1];
    u = p[1];
    if (u == v) return 0;
    if (u != 0 && u != 1) goto a;
    return -1;
a:
    if (v != 0 && v != 1) goto b;
    return -1;
b:
    if (u == 2) return -1;
    if (v == 2) return 1;
    if (u == 3) return -1;
    if (v == 3) return 1;
    if (u == 4) return -1;
    if (v == 4) return 1;
    return 0;
}
