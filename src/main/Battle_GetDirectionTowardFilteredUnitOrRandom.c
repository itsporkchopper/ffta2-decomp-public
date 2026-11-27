#include "types.h"
extern s32 UnitList_BuildFilteredSortedBattleUnits(void *o, u32 a, u32 b);
extern u32 UnitList_GetFilteredBattleUnitAtIndex(void *o, s32 i);
extern u32 Unit_GetBattleSlotProperty(u32 id, u32 k);
extern u32 Rand_NextU32(u32 a);
extern s32 Dir_FromDelta(s32 a, s32 b);
s32 Battle_GetDirectionTowardFilteredUnitOrRandom(u32 *o)
{
    s32 i;
    s32 n;
    u32 c;
    u32 ax, ay, bx, by;
    n = UnitList_BuildFilteredSortedBattleUnits(o, 2, 0);
    if (n == 0) return Rand_NextU32(0) & 3;
    i = 0;
    goto cd;
b:
    c = UnitList_GetFilteredBattleUnitAtIndex(o, i);
    if (o[0] == c) goto nx;
    ax = Unit_GetBattleSlotProperty(o[0], 0x2e) & 0xff;
    ay = Unit_GetBattleSlotProperty(o[0], 0x2f) & 0xff;
    bx = Unit_GetBattleSlotProperty(c, 0x2e) & 0xff;
    by = Unit_GetBattleSlotProperty(c, 0x2f) & 0xff;
    return Dir_FromDelta((s8)(bx - ax), (s8)(by - ay));
nx:
    i++;
cd:
    if (i < n) goto b;
    return Rand_NextU32(0) & 3;
}
