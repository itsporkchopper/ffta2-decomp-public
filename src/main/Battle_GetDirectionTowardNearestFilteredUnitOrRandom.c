#include "types.h"
extern s32 Unit_TestFlag(u32, s32);
extern s32 Rand_NextU16(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern BOOL Unit_HaveDifferentUnitFlagsBit0(u32, u32);
extern s32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 abs(s32);
extern u8 Dir_FromDelta(s32, s32);
/* best lives in the unused fourth argument register slot (r3 is never read) */
u8 Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32 a, s32 b, s32 c, s32 best)
{
    u32 arr[12];
    s32 cnt;
    s32 f1e;
    s32 i;
    s8 xo;
    s8 yo;
    s8 dx;
    s8 dy;
    s32 sum;
    if ((i = Unit_TestFlag(a, 0x1d)) != 0) return Rand_NextU16() % 4;
    f1e = Unit_TestFlag(a, 0x1e);
    yo = 0;
    xo = 0;
    best = 0x400;
    cnt = UnitList_CollectUnits(5, 0, arr, 12);
    i = 0;
    goto cond;
body:
    if (a != arr[i]) {
        if (f1e) {
            if (Unit_HaveDifferentUnitFlagsBit0(a, arr[i])) goto next;
        } else {
            if (!Unit_HaveDifferentUnitFlagsBit0(a, arr[i])) goto next;
        }
        {
            dx = Unit_GetBattleSlotProperty(arr[i], 0x2e);
            dy = Unit_GetBattleSlotProperty(arr[i], 0x2f);
            dx = dx - b;
            dy = dy - c;
            sum = abs(dx) + abs(dy);
            if (sum < best) { xo = dx; best = sum; yo = dy; }
        }
    }
next:
    i++;
cond:
    if (i < cnt) goto body;
    if (xo != 0 || yo != 0) return Dir_FromDelta(xo, yo);
    return Rand_NextU16() % 4;
}
