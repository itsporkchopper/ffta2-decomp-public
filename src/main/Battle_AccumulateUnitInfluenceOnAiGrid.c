#include "types.h"
#pragma opt_loop_invariants off
extern u32 func_02062228(u32 a, u32 b);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 a, u32 b);
extern s32 Unit_TestFlag(u32 a, s32 b);
extern u32 Rand_NextU32(u32 a);
extern s32 Unit_GetBattleSlotProperty(u32 a, s32 b);
extern s32 abs(s32 a);
extern u8 *Battle_GetAiGridCellRecord(u32 *o, u32 x, u32 y);
void Battle_AccumulateUnitInfluenceOnAiGrid(u32 *o0, u32 q0)
{
    s32 y;
    u32 q;
    s32 f;
    s32 x;
    s32 v;
    s32 r;
    s32 t;
    s32 cy;
    u32 *o;
    s32 cx;
    s32 d;
    u8 *e;
    o = o0;
    q = q0;
    f = func_02062228(*o, q);
    if (f != 0) {
        if (Unit_PassesObserverHiddenStateFilter(*o, q) == 0) return;
    }
    if (Unit_TestFlag(*o, 0x1d) != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) f ^= 1;
    }
    if (Unit_TestFlag(*o, 0x1e) != 0) f ^= 1;
    cx = Unit_GetBattleSlotProperty(q, 0x2e);
    cy = Unit_GetBattleSlotProperty(q, 0x2f);
    r = Unit_GetBattleSlotProperty(q, 0x34);
    if (r != 0) r++;
    y = 0;
    goto ycond;
yb:
    x = 0;
    goto xcond;
xb:
    d = abs(x - cx) + abs(y - cy);
    if (d > r) goto xn;
    e = Battle_GetAiGridCellRecord(o, (u8)x, (u8)y);
    t = r - d;
    if (f != 0) {
        v = e[0] + t + 1;
        if (v > 0xff) v = 0xff;
        e[0] = v;
    } else {
        v = e[1] + t + 1;
        if (v > 0xff) v = 0xff;
        e[1] = v;
    }
xn:
    x++;
xcond:
    if (x < ((u8 *)o)[8]) goto xb;
    y++;
ycond:
    if (y < ((u8 *)o)[9]) goto yb;
}
