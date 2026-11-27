#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Unit_FootprintContainsTile(u32 a, u32 b, u32 c, u32 d, u32 e);
#pragma opt_strength_reduction off
s32 Unit_FootprintIntersectsTileList(u8 *p, s32 n, u32 o)
{
    s32 i;
    u32 a = Unit_GetBattleSlotProperty(o, 0x2e) & 0xff;
    u32 b = Unit_GetBattleSlotProperty(o, 0x2f) & 0xff;
    i = 0;
    goto cond;
body:
    if (Unit_FootprintContainsTile(o, a, b, p[i * 2], p[i * 2 + 1]) != 0) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
