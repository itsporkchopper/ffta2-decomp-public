#include "types.h"
typedef struct { s8 x, y, f2, f3; } E;
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern BOOL Unit_PassesObserverHiddenStateFilter(u32, u32);
extern s32 Unit_GetFootprintTiles(u8 *, u32, u32, u32);
extern BOOL func_02062228(u32, u32);
extern void Dir_GetDelta(u32, s8 *, s8 *);
extern BOOL Unit_FootprintContainsTile(u32, u32, u8, u8, u8);
extern BOOL Unit_IsTileTraversable(u32, s32, s32);
extern BOOL Battle_AreTilesWithinOneStepAndHeightLimit(u32, u32, u32, u32, u8);
extern E *Array_FindFourByteRecordByBytePair(E *, s32, u32, u32);
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
s32 Battle_BuildAdjacentUnitRelationScores(E *a, u32 o)
{
    E buf[0x30];
    u32 arr[12];
    u8 pair[0x12];
    s8 s2d, s2c;
    u8 *pr;
    u8 k;
    s32 n;
    u32 uy, ux;
    s8 dy, dx;
    E *ent;
    s32 cnt, i, cntj, j;
    u32 x;
    u8 y;
    u32 v10, e, flag;
    cnt = UnitList_CollectUnits(5, 0, arr, 0xc);
    n = 0;
    MI_CpuFill8(buf, n, 0xc0);
    if (a == 0) a = buf;
    v10 = Unit_GetBattleSlotProperty(o, 0x45);
    i = 0;
    goto icond;
ibody:
    e = arr[i];
    if (e == o) goto inext;
    if (Unit_TestFlagSafe(e, 2) != 0) goto inext;
    if (!Unit_PassesObserverHiddenStateFilter(o, e)) goto inext;
    x = (u8)Unit_GetBattleSlotProperty(e, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(e, 0x2f);
    cntj = Unit_GetFootprintTiles(pair, e, x, y);
    flag = func_02062228(o, e);
    j = 0;
    goto jcond;
jbody:
    {
        pr = pair + j * 2;
        k = 0;
        goto kcond;
kbody:
        {
            Dir_GetDelta(k, &s2d, &s2c);
            dx = pr[0] + s2d;
            dy = pr[1] + s2c;
            uy = (u8)dy;
            ux = (u8)dx;
            if (Unit_FootprintContainsTile(e, x, y, ux, uy)) goto knext;
            if (!Unit_IsTileTraversable(o, dx, dy)) goto knext;
            if (!Battle_AreTilesWithinOneStepAndHeightLimit(v10, ux, uy, pr[0], pr[1])) goto knext;
            ent = Array_FindFourByteRecordByBytePair(a, n, ux, uy);
            if (ent == 0) {
                a[n].x = ux;
                ent = &a[n];
                a[n].y = uy;
                ent->f2 = 0;
                ent->f3 = 0;
                n++;
            }
            if (flag) {
                if (ent->f3 < 0) ent->f3 = 0;
                ent->f3 = ent->f3 + 1;
            } else {
                if (ent->f3 <= 0) ent->f3 = ent->f3 - 1;
            }
            switch (ent->f3 + 4) {
            case 8: ent->f2 = 1; break;
            case 7: ent->f2 = 2; break;
            case 6: ent->f2 = 3; break;
            case 5: ent->f2 = 4; break;
            case 0: ent->f2 = 5; break;
            case 1: ent->f2 = 6; break;
            case 2: ent->f2 = 7; break;
            case 3: ent->f2 = 8; break;
            default: ent->f2 = 0; break;
            }
        }
knext:
        k = k + 1;
kcond:
        if (k < 4) goto kbody;
    }
    j++;
jcond:
    if (j < cntj) goto jbody;
inext:
    i++;
icond:
    if (i < cnt) goto ibody;
    return n;
}
